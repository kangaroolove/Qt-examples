#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QStringList>

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class NavigateWidget;

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
protected:
    void resizeEvent(QResizeEvent* event);
private:
    Ui::Widget *ui;
    void ShowSentence(int index);
    void CenterNavigateWidget();

    NavigateWidget* mNavigateWidget;
    QStringList mSentences;
    int mCurrentIndex = 0;
};
#endif // WIDGET_H
