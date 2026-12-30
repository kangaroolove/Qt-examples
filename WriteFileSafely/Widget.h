#pragma once

#include <QWidget>

class QCheckBox;
class QLabel;
class QPlainTextEdit;

class Widget : public QWidget {
    Q_OBJECT
public:
    Widget(QWidget *parent = nullptr);

private:
    bool saveFile(const QByteArray &data, QString *errorMessage);
    void onSaveClicked();
    void showFileOnDisk();

    QString mFilePath;
    QPlainTextEdit *mEditor;
    QPlainTextEdit *mFileView;
    QCheckBox *mSimulateFailure;
    QLabel *mStatus;
};
