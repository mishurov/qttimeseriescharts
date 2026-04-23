// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: GPL-3.0-only

#ifndef TESTRUNNER_H
#define TESTRUNNER_H

#include <QtTest/QTest>

template <typename TestClass>
void runTests(int argc, char* argv[], int* status)
{
    QCoreApplication app(argc, argv);
    TestClass tc;
    *status |= QTest::qExec(&tc, argc, argv);
}

#endif // TESTRUNNER_H
