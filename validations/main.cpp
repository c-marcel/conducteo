#include <tests/Tests.h>

#include <QApplication>
#include <iostream>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    Tests tests;
    const std::string report = tests.exec();
    std::cout << report << std::endl;

    return report.find("FAILED") == std::string::npos ? 0 : 1;
}
