#include <DeviceManager/app/AppInfo.hpp>
#include <DeviceManager/backend/MockDeviceBackend.hpp>
#include <DeviceManager/domain/OperationResult.hpp>
#include <DeviceManager/services/ProfileService.hpp>
#include <DeviceManager/storage/FileProfileStore.hpp>
#include <DeviceManager/storage/PresetRepository.hpp>

#include <QSignalSpy>
#include <QTemporaryDir>
#include <QtTest/QtTest>

class TemplateArchitectureTests final : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void appInfoIsPresent();
    void bundledPresetsLoad();
    void profileServiceAppliesPresetToStore();
    void mockBackendEmitsResultWhenProfileIsApplied();
};

void TemplateArchitectureTests::initTestCase()
{
    Q_INIT_RESOURCE(resources);
    qRegisterMetaType<DeviceManager::OperationResult>();
}

void TemplateArchitectureTests::appInfoIsPresent()
{
    QVERIFY(!DeviceManager::applicationName().isEmpty());
    QVERIFY(!DeviceManager::applicationVersion().isEmpty());
    QVERIFY(!DeviceManager::applicationDescription().isEmpty());
}

void TemplateArchitectureTests::bundledPresetsLoad()
{
    DeviceManager::PresetRepository repository;
    QString errorMessage;
    const QVector<DeviceManager::Profile> presets = repository.loadBundledPresets(&errorMessage);

    QVERIFY2(errorMessage.isEmpty(), qPrintable(errorMessage));
    QCOMPARE(presets.size(), 3);
    QCOMPARE(presets.first().id, QStringLiteral("balanced"));
}

void TemplateArchitectureTests::profileServiceAppliesPresetToStore()
{
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());

    DeviceManager::PresetRepository repository;
    DeviceManager::FileProfileStore store(tempDir.filePath(QStringLiteral("profiles/active.json")));
    DeviceManager::ProfileService service(repository, store);

    DeviceManager::Profile appliedProfile;
    const DeviceManager::OperationResult result = service.applyPreset(QStringLiteral("quiet"), &appliedProfile);

    QVERIFY2(result.success, qPrintable(result.message));
    QCOMPARE(appliedProfile.id, QStringLiteral("quiet"));
    QVERIFY(store.readActiveProfile().has_value());
}

void TemplateArchitectureTests::mockBackendEmitsResultWhenProfileIsApplied()
{
    DeviceManager::MockDeviceBackend backend;
    QSignalSpy spy(&backend, &DeviceManager::DeviceBackend::operationFinished);

    backend.applyProfile(QStringLiteral("performance"));

    QCOMPARE(spy.count(), 1);
}

QTEST_MAIN(TemplateArchitectureTests)

#include "test_template_architecture.moc"
