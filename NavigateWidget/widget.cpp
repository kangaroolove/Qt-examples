#include "widget.h"
#include "ui_widget.h"
#include "NavigateWidget.h"
#include <QDebug>
#include <QPainter>
#include <QMouseEvent>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
    , mNavigateWidget(new NavigateWidget(this))
{
    ui->setupUi(this);

    mNavigateWidget->SetPrevStepButtonText("Prev Step");
    mNavigateWidget->SetNextStepButtonText("Next Step");

    mSentences = {
        "One obvious solution would be to improve public transport so that workers have more choice over how to get to work.",
        "Another approach would be to encourage companies to offer flexible working hours, which would reduce congestion during the rush hour.",
        "Finally, allowing employees to work from home a few days a week could cut the number of commuters on the roads."
    };

    connect(mNavigateWidget, &NavigateWidget::PressedPrevStepButton, this, [this]() {
        ShowSentence(mCurrentIndex - 1);
    });
    connect(mNavigateWidget, &NavigateWidget::PressedNextStepButton, this, [this]() {
        ShowSentence(mCurrentIndex + 1);
    });

    ShowSentence(0);
}

void Widget::ShowSentence(int index)
{
    if (index < 0 || index >= mSentences.size())
        return;

    mCurrentIndex = index;
    mNavigateWidget->SetText(mSentences.at(mCurrentIndex));
}

void Widget::CenterNavigateWidget()
{
    mNavigateWidget->move((this->width() - mNavigateWidget->width()) / 2, this->height() - mNavigateWidget->height());
}

Widget::~Widget()
{
    delete ui;
}

void Widget::resizeEvent(QResizeEvent* event)
{
    CenterNavigateWidget();

    QWidget::resizeEvent(event);
}
