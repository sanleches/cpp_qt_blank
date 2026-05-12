#include <MyProject/public.hpp>

#include <QtTest/QtTest>

class PublicApiTests final : public QObject {
    Q_OBJECT

private slots:
    void applicationNameIsPresent();
    void applicationVersionIsPresent();
    void welcomeMessageContainsNameAndVersion();
};

void PublicApiTests::applicationNameIsPresent()
{
    QVERIFY(!MyProject::applicationName().isEmpty());
}

void PublicApiTests::applicationVersionIsPresent()
{
    QVERIFY(!MyProject::applicationVersion().isEmpty());
}

void PublicApiTests::welcomeMessageContainsNameAndVersion()
{
    const QString message = MyProject::welcomeMessage();
    QVERIFY(message.contains(MyProject::applicationName()));
    QVERIFY(message.contains(MyProject::applicationVersion()));
}

QTEST_MAIN(PublicApiTests)

#include "test_public_api.moc"
