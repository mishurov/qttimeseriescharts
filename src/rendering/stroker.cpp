// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "stroker_p.h"
#include <QtGui/QPen>

QT_BEGIN_NAMESPACE

#define CURVE_FLATNESS M_PI / 8
#define REPETITION_LIMIT 10000

class SubpathFlatIterator
{
public:
    SubpathFlatIterator(const QList<Dasher::Element> *path, qreal threshold)
        : m_path(path)
        , m_pos(0)
        , m_curveIndex(-1) {}

    inline bool hasNext() const { return m_curveIndex >= 0 || m_pos < m_path->size(); }

    Dasher::Element next()
    {
        Q_ASSERT(hasNext());
        if (m_curveIndex >= 0) {
                Dasher::Element e = {
                    QPainterPath::LineToElement,
                    m_curve.at(m_curveIndex).x(),
                    m_curve.at(m_curveIndex).y()
                };
                ++m_curveIndex;
                if (m_curveIndex >= m_curve.size())
                    m_curveIndex = -1;
                return e;
        }
        Dasher::Element e = m_path->at(m_pos);
        Q_ASSERT(e.type == QPainterPath::LineToElement
                 || e.type == QPainterPath::MoveToElement);
        ++m_pos;
        return e;
    }

private:
    const QList<Dasher::Element> *m_path;
    int m_pos;
    QPolygonF m_curve;
    int m_curveIndex;
};


bool Dasher::qreal2d::isFinite() { return qIsFinite(x) && qIsFinite(y); }

Dasher::Element::operator Dasher::qreal2d() { qreal2d pt = { x, y }; return pt; }

Dasher::Dasher()
    : m_points(0)
    , m_types(0)
    , m_dashOffset(0)
    , m_strokeWidth(1)
    , m_miterLimit(1)
    , m_dashThreshold(0.25)
    , m_elements(0)
{}

void Dasher::process(
    const QList<qreal>& coords,
    const QList<QPainterPath::ElementType>& pathTypes,
    const QPen &pen
) {
    m_points.clear();
    m_types.clear();

    const qreal *pts = coords.data();
    const QPainterPath::ElementType *types = pathTypes.data();
    int count = pathTypes.count();

    qreal width = pen.widthF();
    if (width == 0)
        width = 1;

    m_strokeWidth = width;
    m_dashPattern = pen.dashPattern();
    m_dashOffset = pen.dashOffset();
    m_miterLimit = pen.miterLimit();

    if (count < 2)
        return;

    m_elements.clear();

    const qreal *endPts = pts + (count << 1);

    while (pts < endPts)
    {
        switch (*types)
        {
            case QPainterPath::MoveToElement:
                moveTo(pts[0], pts[1]);
                pts += 2;
                ++types;
                break;
            case QPainterPath::LineToElement:
                lineTo(pts[0], pts[1]);
                pts += 2;
                ++types;
                break;
            default:
                break;
        }
    }

    if (m_elements.size() > 1)
        processCurrentSubpath();
}

int Dasher::elementCount() const { return m_types.size(); }

qreal* Dasher::points() { return m_points.data(); }

QPainterPath::ElementType* Dasher::elementTypes() { return m_types.data(); }

inline void Dasher::addElement(QPainterPath::ElementType type, qreal x, qreal y) {
    m_points.append(x);
    m_points.append(y);
    m_types.append(type);
}

static inline bool lineRectIntersectsRect(
    Dasher::qreal2d p1,
    Dasher::qreal2d p2,
    const Dasher::qreal2d &tl,
    const Dasher::qreal2d &br
) {
    return ((p1.x > tl.x || p2.x > tl.x) && (p1.x < br.x || p2.x < br.x)
            && (p1.y > tl.y || p2.y > tl.y) && (p1.y < br.y || p2.y < br.y));
}

void Dasher::processCurrentSubpath()
{
    int dashCount = qMin(m_dashPattern.size(), 32);
    qreal dashes[32];

    qreal longestLength = 0;
    qreal sumLength = 0;
    for (int i=0; i < dashCount; ++i) {
        dashes[i] = qMax(m_dashPattern.at(i), qreal(0)) * m_strokeWidth;
        sumLength += dashes[i];
        if (dashes[i] > longestLength)
            longestLength = dashes[i];
    }

    if (qFuzzyIsNull(sumLength))
        return;

    qreal invSumLength = qreal(1) / sumLength;

    Q_ASSERT(dashCount > 0);

    dashCount = dashCount & -2; // Round down to even number

    int idash = 0; // Index to current dash
    qreal pos = 0; // The position on the curve, 0 <= pos <= path.length
    qreal elen = 0; // element length
    qreal doffset = m_dashOffset * m_strokeWidth;

    // make sure doffset is in range [0..sumLength)
    doffset = std::fmod(doffset, sumLength);
    if (doffset < 0)
        doffset += sumLength;

    while (doffset >= dashes[idash])
    {
        doffset -= dashes[idash];
        if (++idash >= dashCount)
            idash = 0;
    }

    qreal estart = 0; // The elements starting position
    qreal estop = 0; // The element stop position

    QLineF cline;

    SubpathFlatIterator it(&m_elements, m_dashThreshold);
    qreal2d prev = it.next();
    if (!prev.isFinite())
        return;

    qreal2d moveToPos = prev;
    qreal2d lineToPos;

    bool hasMoveTo = false;
    while (it.hasNext())
    {
        Dasher::Element e = it.next();
        if (!qreal2d(e).isFinite())
                continue;

        Q_ASSERT(e.type == QPainterPath::LineToElement);
        cline = QLineF(prev.x, prev.y, e.x, e.y);
        elen = cline.length();

        estop = estart + elen;

        bool done = pos >= estop;

        // Check if the entire line should be clipped away or simplified
        bool skipDashing = elen * invSumLength > REPETITION_LIMIT;
        int maxDashes = dashCount;
        if (skipDashing) {
            // Cut away full dash sequences.
            elen -= std::floor(elen * invSumLength) * sumLength;
            // Update dash offset.
            while (!done) {
                qreal dpos = pos + dashes[idash] - doffset - estart;

                Q_ASSERT(dpos >= 0);

                if (dpos > elen) { // dash extends this line
                    doffset = dashes[idash] - (dpos - elen); // subtract the part already used
                    pos = estop; // move pos to next path element
                    done = true;
                } else { // Dash is on this line
                    pos = --maxDashes > 0 ? dpos + estart : estop;
                    done = pos >= estop;
                    if (++idash >= dashCount)
                        idash = 0;
                    doffset = 0; // full segment so no offset on next.
                }
            }
            // skip costly dashing, just draw solid line
            if (!hasMoveTo) {
                emitMoveTo(moveToPos.x, moveToPos.y);
                hasMoveTo = true;
            }
            emitLineTo(e.x, e.y);
            moveToPos = e;
        }

        // Dash away...
        while (!done)
        {
            QPointF p2;

            bool hasOffset = doffset > 0;
            bool evenDash = (idash & 1) == 0;
            qreal dpos = pos + dashes[idash] - doffset - estart;

            Q_ASSERT(dpos >= 0);

            if (dpos > elen) { // dash extends this line
                doffset = dashes[idash] - (dpos - elen); // subtract the part already used
                pos = estop; // move pos to next path element
                done = true;
                p2 = cline.p2();
            } else { // Dash is on this line
                p2 = cline.pointAt(dpos/elen);
                pos = dpos + estart;
                done = pos >= estop;
                if (++idash >= dashCount)
                    idash = 0;
                doffset = 0; // full segment so no offset on next.
            }

            if (evenDash) {
                lineToPos.x = p2.x();
                lineToPos.y = p2.y();

                // If we have an offset, we're continuing a dash
                // from a previous element and should only
                // continue the current dash, without starting a
                // new subpath.
                if (!hasOffset || !hasMoveTo) {
                    emitMoveTo(moveToPos.x, moveToPos.y);
                    hasMoveTo = true;
                }

                emitLineTo(lineToPos.x, lineToPos.y);
                moveToPos = lineToPos;
            } else {
                moveToPos.x = p2.x();
                moveToPos.y = p2.y();
            }
        }

        // Shuffle to the next cycle...
        estart = estop;
        prev = e;
    }
}

inline void Dasher::moveTo(qreal x, qreal y)
{
    if (m_elements.size()>1)
        processCurrentSubpath();
    m_elements.clear();
    Element e = { QPainterPath::MoveToElement, x, y };
    m_elements.append(e);
}

inline void Dasher::lineTo(qreal x, qreal y)
{
    Element e = { QPainterPath::LineToElement, x, y };
    m_elements.append(e);
}

inline void Dasher::emitMoveTo(qreal x, qreal y)
{
    addElement(QPainterPath::MoveToElement, x, y);
}

inline void Dasher::emitLineTo(qreal x, qreal y)
{
    addElement(QPainterPath::LineToElement, x, y);
}


Stroker::Stroker()
    : m_vertices(0)
    , m_index(0)
    , m_cx(0)
    , m_cy(0)
    , m_nvx(0)
    , m_nvy(0)
    , m_width(1)
    , m_miterLimit(2)
    , m_joinStyle(Qt::BevelJoin)
{}

void Stroker::skipDuplicatePoints(const qreal **pts, const qreal *endPts)
{
    while (
        (*pts + 2) < endPts
        && float((*pts)[0]) == float((*pts)[2])
        && float((*pts)[1]) == float((*pts)[3])
    ) {
        *pts += 2;
    }
}

void Stroker::process(const QPainterPath& path, const QPen& pen)
{
    int count = path.elementCount();
    if (count < 2)
        return;
    m_vertices.clear();
    m_index = 0;

    m_width = pen.widthF() * 0.5;
    m_joinStyle = pen.joinStyle();
    m_capStyle = pen.capStyle();
    m_miterLimit = pen.miterLimit() * pen.widthF();

    if (m_width <= 0.5) {
        if (m_capStyle == Qt::RoundCap)
            m_capStyle = Qt::SquareCap;
        if (m_joinStyle == Qt::RoundJoin)
            m_joinStyle = Qt::MiterJoin;
        m_roundness = 1;
    } else {
        m_roundness = qMax<int>(4, m_width * CURVE_FLATNESS);
    }

    if (m_roundness > 24)
        m_roundness = 24;

    m_sinTheta = qFastSin(M_PI / m_roundness);
    m_cosTheta = qFastCos(M_PI / m_roundness);

    bool isDash = !pen.dashPattern().empty();

    // TODO use QPainterPath instead of pointers to remove this loop
    QList<qreal> coords;
    QList<QPainterPath::ElementType> pathTypes;
    for (int i = 0; i < count; i++) {
        auto element = path.elementAt(i);
        coords.append({ element.x, element.y });
        pathTypes.append(element.type);
    }

    const qreal *pts = coords.data();
    const QPainterPath::ElementType *types = pathTypes.data();
    if (isDash) {
        m_dasher.process(coords, pathTypes, pen);
        pts = m_dasher.points();
        types = m_dasher.elementTypes();
        count = m_dasher.elementCount();
    }

    bool endsAtStart = false;
    const qreal *endPts = pts + (count << 1);
    const qreal *startPts = nullptr;
    QPainterPath::ElementType previousType = QPainterPath::MoveToElement;
    Qt::PenCapStyle cap = m_capStyle;

    while (pts < endPts)
    {
        switch (*types)
        {
            case QPainterPath::MoveToElement:
            {
                int end = (endPts - pts) / 2;
                int nextMoveElement = 1;
                bool hasValidLineSegments = false;
                while (
                    nextMoveElement < end
                    && types[nextMoveElement] != QPainterPath::MoveToElement
                ) {
                    if (!hasValidLineSegments) {
                        hasValidLineSegments =
                            float(pts[0]) != float(pts[nextMoveElement * 2]) ||
                            float(pts[1]) != float(pts[nextMoveElement * 2 + 1]);
                    }
                    ++nextMoveElement;
                }

                if (!hasValidLineSegments) {
                    pts += 2 * nextMoveElement;
                    types += nextMoveElement;
                    continue;
                }

                if (previousType != QPainterPath::MoveToElement)
                    endCapOrJoinClosed(startPts, endsAtStart);

                startPts = pts;
                skipDuplicatePoints(&startPts, endPts); // Skip duplicates to find correct normal.
                if (startPts + 2 >= endPts)
                    return; // Nothing to see here...

                endsAtStart =
                    float(startPts[0]) == float(pts[nextMoveElement * 2 - 2])
                    && float(startPts[1]) == float(pts[nextMoveElement * 2 - 1]);
                if (endsAtStart)
                    m_capStyle = Qt::FlatCap;

                moveTo(startPts);
                m_capStyle = cap;
                previousType = QPainterPath::MoveToElement;
                //previousPts = pts;
                pts+=2;
                ++types;
                break;
            }
            case QPainterPath::LineToElement:
                if (
                    float(m_cx) != float(pts[0])
                    || float(m_cy) != float(pts[1])
                ) {
                    if (previousType != QPainterPath::MoveToElement)
                        join(pts);
                    lineTo(pts);
                    previousType = QPainterPath::LineToElement;
                    //previousPts = pts;
                }
                pts+=2;
                ++types;
                break;
            default:
                Q_ASSERT(false);
                break;
        }
    }
    if (previousType != QPainterPath::MoveToElement)
        endCapOrJoinClosed(startPts, endsAtStart);
}

int Stroker::vertexCount() const { return m_vertices.size(); }

const float* Stroker::vertices() const { return m_vertices.data(); }

void Stroker::moveTo(const qreal *pts)
{
    m_cx = pts[0];
    m_cy = pts[1];

    float x2 = pts[2];
    float y2 = pts[3];
    normalVector(m_cx, m_cy, x2, y2, &m_nvx, &m_nvy);

    bool invisibleJump = m_vertices.size();

    switch (m_capStyle)
    {
        case Qt::FlatCap:
            if (invisibleJump) {
                m_vertices.append(m_cx + m_nvx);
                m_vertices.append(m_cy + m_nvy);
            }
            break;
        case Qt::SquareCap:
        {
            float sx = m_cx - m_nvy;
            float sy = m_cy + m_nvx;
            if (invisibleJump) {
                m_vertices.append(sx + m_nvx);
                m_vertices.append(sy + m_nvy);
            }
            emitLineSegment(sx, sy, m_nvx, m_nvy);
            break;
        }
        case Qt::RoundCap:
        {
            QVarLengthArray<float> points;
            arcPoints(m_cx, m_cy, m_cx + m_nvx, m_cy + m_nvy, m_cx - m_nvx, m_cy - m_nvy, points);
            m_vertices.resize(m_vertices.size() + points.size() + 2 * int(invisibleJump));
            int count = m_vertices.size();
            int front = 0;
            int end = points.size() / 2;
            while (front != end)
            {
                m_vertices[--count] = points[2 * end - 1];
                m_vertices[--count] = points[2 * end - 2];
                --end;
                if (front == end)
                    break;
                m_vertices[--count] = points[2 * front + 1];
                m_vertices[--count] = points[2 * front + 0];
                ++front;
            }

            if (invisibleJump) {
                m_vertices[count - 1] = m_vertices.at(count + 1);
                m_vertices[count - 2] = m_vertices.at(count + 0);
            }
            break;
        }
        default:
            break; // ssssh gcc...
    }
    emitLineSegment(m_cx, m_cy, m_nvx, m_nvy);
}


void Stroker::join(const qreal *pts)
{
    normalVector(m_cx, m_cy, pts[0], pts[1], &m_nvx, &m_nvy);
    switch (m_joinStyle) {
        case Qt::BevelJoin:
            break;
        case Qt::SvgMiterJoin:
        case Qt::MiterJoin:
        {
            // Find out on which side the join should be.
            int count = m_vertices.size();
            float prevNvx = m_vertices.at(count - 2) - m_cx;
            float prevNvy = m_vertices.at(count - 1) - m_cy;
            float xprod = prevNvx * m_nvy - prevNvy * m_nvx;
            float px, py, qx, qy;

            // If the segments are parallel, use bevel join.
            if (qFuzzyIsNull(xprod))
                break;

            // Find the corners of the previous and next segment to join.
            if (xprod < 0) {
                px = m_vertices.at(count - 2);
                py = m_vertices.at(count - 1);
                qx = m_cx - m_nvx;
                qy = m_cy - m_nvy;
            } else {
                px = m_vertices.at(count - 4);
                py = m_vertices.at(count - 3);
                qx = m_cx + m_nvx;
                qy = m_cy + m_nvy;
            }

            // Find intersection point.
            float pu = px * prevNvx + py * prevNvy;
            float qv = qx * m_nvx + qy * m_nvy;
            float ix = (m_nvy * pu - prevNvy * qv) / xprod;
            float iy = (prevNvx * qv - m_nvx * pu) / xprod;

            // Check that the distance to the intersection point is less than the miter limit.
            if ((ix - px) * (ix - px) + (iy - py) * (iy - py) <= m_miterLimit * m_miterLimit) {
                m_vertices.append(ix);
                m_vertices.append(iy);
                m_vertices.append(ix);
                m_vertices.append(iy);
            }
            // else
            // Do a plain bevel join if the miter limit is exceeded or if
            // the lines are parallel. This is not what the raster
            // engine's stroker does, but it is both faster and similar to
            // what some other graphics API's do.
            break;
        }
        case Qt::RoundJoin:
        {
            QVarLengthArray<float> points;
            int count = m_vertices.size();
            float prevNvx = m_vertices.at(count - 2) - m_cx;
            float prevNvy = m_vertices.at(count - 1) - m_cy;
            if (m_nvx * prevNvy - m_nvy * prevNvx < 0) {
                arcPoints(0, 0, m_nvx, m_nvy, -prevNvx, -prevNvy, points);
                for (int i = points.size() / 2; i > 0; --i)
                    emitLineSegment(m_cx, m_cy, points[2 * i - 2], points[2 * i - 1]);
            } else {
                arcPoints(0, 0, -prevNvx, -prevNvy, m_nvx, m_nvy, points);
                for (int i = 0; i < points.size() / 2; ++i)
                    emitLineSegment(m_cx, m_cy, points[2 * i + 0], points[2 * i + 1]);
            }
            break;
        }
        default:
            break;
    }

    emitLineSegment(m_cx, m_cy, m_nvx, m_nvy);
}


void Stroker::arcPoints(
    float cx,
    float cy,
    float fromX,
    float fromY,
    float toX,
    float toY,
    QVarLengthArray<float> &points
) {
    float dx1 = fromX - cx;
    float dy1 = fromY - cy;
    float dx2 = toX - cx;
    float dy2 = toY - cy;

    // while more than 180 degrees left:
    while (dx1 * dy2 - dx2 * dy1 < 0)
    {
        float tmpx = dx1 * m_cosTheta - dy1 * m_sinTheta;
        float tmpy = dx1 * m_sinTheta + dy1 * m_cosTheta;
        dx1 = tmpx;
        dy1 = tmpy;
        points.append(cx + dx1);
        points.append(cy + dy1);
    }

    // while more than 90 degrees left:
    while (dx1 * dx2 + dy1 * dy2 < 0)
    {
        float tmpx = dx1 * m_cosTheta - dy1 * m_sinTheta;
        float tmpy = dx1 * m_sinTheta + dy1 * m_cosTheta;
        dx1 = tmpx;
        dy1 = tmpy;
        points.append(cx + dx1);
        points.append(cy + dy1);
    }

    // while more than 0 degrees left:
    while (dx1 * dy2 - dx2 * dy1 > 0)
    {
        float tmpx = dx1 * m_cosTheta - dy1 * m_sinTheta;
        float tmpy = dx1 * m_sinTheta + dy1 * m_cosTheta;
        dx1 = tmpx;
        dy1 = tmpy;
        points.append(cx + dx1);
        points.append(cy + dy1);
    }

    // remove last point which was rotated beyond [toX, toY].
    if (!points.isEmpty())
        points.resize(points.size() - 2);
}


void Stroker::endCapOrJoinClosed(const qreal *start, bool endsAtStart)
{
    if (endsAtStart)
        join(start + 2);
    else
        endCap();

    int count = m_vertices.size();

    // Copy the (x, y) values because QDataBuffer::add(const float& t)
    // may resize the buffer, which will leave t pointing at the
    // previous buffer's memory region if we don't copy first.
    float x = m_vertices.at(count-2);
    float y = m_vertices.at(count-1);
    m_vertices.append(x);
    m_vertices.append(y);
}


void Stroker::endCap()
{
    switch (m_capStyle)
    {
        case Qt::FlatCap:
            break;
        case Qt::SquareCap:
            emitLineSegment(m_cx + m_nvy, m_cy - m_nvx, m_nvx, m_nvy);
            break;
        case Qt::RoundCap:
        {
            QVarLengthArray<float> points;
            int count = m_vertices.size();
            arcPoints(
                m_cx,
                m_cy,
                m_vertices.at(count - 2),
                m_vertices.at(count - 1),
                m_vertices.at(count - 4),
                m_vertices.at(count - 3),
                points
            );
            int front = 0;
            int end = points.size() / 2;
            while (front != end)
            {
                m_vertices.append(points[2 * end - 2]);
                m_vertices.append(points[2 * end - 1]);
                --end;
                if (front == end)
                    break;
                m_vertices.append(points[2 * front + 0]);
                m_vertices.append(points[2 * front + 1]);
                ++front;
            }
            break;
        }
        default:
            break; // to shut gcc up...
    }
}

inline void Stroker::normalVector(
    float x1,
    float y1,
    float x2,
    float y2,
    float *nx,
    float *ny
) {
    const float dx = x2 - x1;
    const float dy = y2 - y1;
    const float pw = m_width / qHypot(dx, dy);

    *nx = -dy * pw;
    *ny = dx * pw;
}

inline void Stroker::emitLineSegment(float x, float y, float vx, float vy)
{
    m_vertices.append(x + vx);
    m_vertices.append(y + vy);
    m_vertices.append(x - vx);
    m_vertices.append(y - vy);
}

void Stroker::lineTo(const qreal *pts)
{
    emitLineSegment(pts[0], pts[1], m_nvx, m_nvy);
    m_cx = pts[0];
    m_cy = pts[1];
}

QT_END_NAMESPACE
