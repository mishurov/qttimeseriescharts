// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: GPL-3.0-only

#include "tst_qsimpletablemodel.h"
#include "tst_modelmappers.h"

#include "testrunner.h"

int main(int argc, char *argv[])
{
    int status = 0;

    runTests<tst_QSimpleTableModel>(argc, argv, &status);
    runTests<tst_QModelMappers>(argc, argv, &status);

    return status;
}
