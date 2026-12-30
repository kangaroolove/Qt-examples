#include "Widget.h"

#include <QCheckBox>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSaveFile>
#include <QVBoxLayout>

Widget::Widget(QWidget *parent)
    : QWidget(parent),
      mFilePath(QDir(QCoreApplication::applicationDirPath())
                    .filePath("example.txt")),
      mEditor(new QPlainTextEdit("Hello QSaveFile")),
      mFileView(new QPlainTextEdit),
      mSimulateFailure(new QCheckBox("Simulate a failure while writing")),
      mStatus(new QLabel) {
    mFileView->setReadOnly(true);
    mStatus->setWordWrap(true);
    auto saveButton = new QPushButton("Save");

    auto layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("Text to save:"));
    layout->addWidget(mEditor);
    layout->addWidget(mSimulateFailure);
    layout->addWidget(saveButton);
    layout->addWidget(new QLabel("File on disk: " +
                                 QDir::toNativeSeparators(mFilePath)));
    layout->addWidget(mFileView);
    layout->addWidget(mStatus);

    connect(saveButton, &QPushButton::clicked, this, &Widget::onSaveClicked);

    showFileOnDisk();
}

// QFile with WriteOnly truncates the existing file as soon as it is opened, so
// a crash or a full disk during the write destroys the old content.
// QSaveFile writes to a temporary file in the same folder instead, and only
// replaces the real file in commit(), once everything has been written.
bool Widget::saveFile(const QByteArray &data, QString *errorMessage) {
    QSaveFile file(mFilePath);
    if (!file.open(QIODevice::WriteOnly)) {
        *errorMessage = file.errorString();
        return false;
    }

    if (mSimulateFailure->isChecked()) {
        // Write only half of the data, then give up. cancelWriting() makes
        // commit() fail, just as a real write error would.
        file.write(data.first(data.size() / 2));
        file.cancelWriting();
    } else {
        // No need to check each write(): QSaveFile remembers write errors and
        // commit() reports them.
        file.write(data);
    }

    // Without commit(), the temporary file is discarded and nothing is saved.
    if (!file.commit()) {
        // cancelWriting() does not set an error string of its own.
        *errorMessage = mSimulateFailure->isChecked() ? "simulated failure"
                                                      : file.errorString();
        return false;
    }
    return true;
}

void Widget::onSaveClicked() {
    QString errorMessage;
    if (saveFile(mEditor->toPlainText().toUtf8(), &errorMessage))
        mStatus->setText("Saved.");
    else
        mStatus->setText("Save failed, the file on disk is unchanged: " +
                         errorMessage);

    showFileOnDisk();
}

void Widget::showFileOnDisk() {
    QFile file(mFilePath);
    if (file.open(QIODevice::ReadOnly))
        mFileView->setPlainText(QString::fromUtf8(file.readAll()));
    else
        mFileView->setPlainText("(" + file.errorString() + ")");
}
