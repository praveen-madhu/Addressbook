/**
 * @file main_test.cpp
 * @brief Entry point for the combined unit test binary.
 *
 * Each test class is defined in its own file as a header-only translation unit
 * (using the #pragma once guard). We include them here so that a single
 * executable runs all suites and exits with a non-zero code if any test fails.
 *
 * Qt Test does not natively support multiple QObject-derived test classes in
 * one binary, so we drive each suite manually via QTest::qExec().
 */

#include <QCoreApplication>
#include <QtTest/QtTest>

// Pull in the test class definitions.
// Each file is guarded by #pragma once so double-inclusion is safe.
#include "tst_validator.cpp"
#include "tst_databasemanager.cpp"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    app.setAttribute(Qt::AA_Use96Dpi, true);

    int status = 0;

    {
        TestValidator suite;
        status |= QTest::qExec(&suite, argc, argv);
    }
    {
        TestDatabaseManager suite;
        status |= QTest::qExec(&suite, argc, argv);
    }

    return status;
}
