#pragma once

#include <QMainWindow>
#include <QComboBox>
#include <QPushButton>
#include <QPlainTextEdit>
#include <QLineEdit>
#include <QCheckBox>
#include <QLabel>
#include <QSpinBox>
#include <QTabWidget>
#include <QTimer>
#include <QMap>
#include <QStringList>
#include "SerialManager.h"
#include "OscilloscopeWidget.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onRefreshPorts();
    void onToggleConnection();
    void onAbout();

    // CAN
    void onSendCan();
    void onClearCanRecv();
    // USART1
    void onSendUsart1();
    void onClearUsart1Recv();
    // USART2
    void onSendUsart2();
    void onClearUsart2Recv();
    // SPI
    void onSendSpi();
    void onClearSpiRecv();
    // I2C
    void onSendI2c();
    void onClearI2cRecv();
    // ADC
    void onAdcStartStop();
    void onAdcSetRate();
    void onClearAdcRecv();
    // System
    void onQueryInfo();
    void onSetUsart1Baud();
    void onSetUsart2Baud();
    void onSetCanBaud();
    void onSetI2c1Speed();
    void onSetI2c2Speed();
    void onSetSpi1Presc();
    // Debug
    void onClearDebug();

    // 信号处理
    void onPortOpened(const QString &portName);
    void onPortClosed();
    void onError(const QString &error);
    void onRawDataReceived(const QByteArray &data);
    void onCanFrameReceived(uint32_t id, bool extended, bool rtr, const QByteArray &data);
    void onUsartDataReceived(uint8_t channel, const QByteArray &data);
    void onSpiResponseReceived(uint8_t result, const QByteArray &readData);
    void onI2cResponseReceived(uint8_t channel, uint8_t result, const QByteArray &readData);
    void onAdcDataReceived(uint16_t seqNum, const QByteArray &rawData);
    void onDeviceInfoReceived(uint8_t verMajor, uint8_t verMinor, uint8_t chCount);
    void onSysCmdResult(uint8_t cmd, uint8_t result);

    // UI 节流
    void onFlushPendingText();

private:
    void setupUi();
    void applyTheme();
    QString byteArrayToHex(const QByteArray &data, bool spaced = true);
    QByteArray hexStringToBytes(const QString &hex);
    void appendPending(QPlainTextEdit *edit, const QString &text);

    SerialManager *m_serialManager;

    // UI 节流：批量刷新待显示文本
    QTimer *m_flushTimer;
    QMap<QPlainTextEdit*, QStringList> m_pendingText;

    // 连接区
    QComboBox *m_portCombo;
    QComboBox *m_baudCombo;
    QPushButton *m_refreshBtn;
    QPushButton *m_connectBtn;
    QLabel *m_statusLabel;

    // CAN
    QPlainTextEdit *m_canRecvEdit;
    QSpinBox *m_canIdSpin;
    QCheckBox *m_canExtCheck;
    QCheckBox *m_canRtrCheck;
    QLineEdit *m_canDataEdit;
    QCheckBox *m_canHexRecvCheck;

    // USART1
    QPlainTextEdit *m_usart1RecvEdit;
    QLineEdit *m_usart1SendEdit;
    QCheckBox *m_usart1HexSendCheck;
    QCheckBox *m_usart1HexRecvCheck;

    // USART2
    QPlainTextEdit *m_usart2RecvEdit;
    QLineEdit *m_usart2SendEdit;
    QCheckBox *m_usart2HexSendCheck;
    QCheckBox *m_usart2HexRecvCheck;

    // SPI
    QPlainTextEdit *m_spiRecvEdit;
    QLineEdit *m_spiWriteEdit;
    QSpinBox *m_spiReadLenSpin;

    // I2C
    QPlainTextEdit *m_i2cRecvEdit;
    QComboBox *m_i2cChannelCombo;
    QComboBox *m_i2cOpCombo;
    QSpinBox *m_i2cDevAddrSpin;
    QLineEdit *m_i2cMemAddrEdit;
    QSpinBox *m_i2cMemAddrLenSpin;
    QLineEdit *m_i2cDataEdit;
    QSpinBox *m_i2cReadLenSpin;

    // ADC
    OscilloscopeWidget *m_adcScope;
    QPlainTextEdit *m_adcRecvEdit;
    QPushButton *m_adcStartStopBtn;
    QSpinBox *m_adcPscSpin;
    QSpinBox *m_adcPerSpin;
    QComboBox *m_adcTrigModeCombo;
    QComboBox *m_adcTrigEdgeCombo;
    QDoubleSpinBox *m_adcTrigLevelSpin;
    QPushButton *m_adcArmBtn;
    bool m_adcRunning;

    // System
    QPlainTextEdit *m_sysLogEdit;
    QSpinBox *m_sysUsart1BaudSpin;
    QSpinBox *m_sysUsart2BaudSpin;
    QSpinBox *m_sysCanBaudSpin;
    QComboBox *m_sysI2c1SpeedCombo;
    QComboBox *m_sysI2c2SpeedCombo;
    QComboBox *m_sysSpiPrescCombo;

    // Debug
    QPlainTextEdit *m_debugEdit;
};
