// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QTTIMESERIESCHARTS_EXPORTS_H
#define QTTIMESERIESCHARTS_EXPORTS_H

#include <QtCore/qglobal.h>

#if defined(QT_TIMESERIESCHARTS_LIB)
#  define Q_TIMESERIESCHARTS_EXPORT Q_DECL_EXPORT
#else
#  define Q_TIMESERIESCHARTS_EXPORT Q_DECL_IMPORT
#endif

#endif // QTTIMESERIESCHARTS_EXPORTS_H
