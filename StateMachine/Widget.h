#pragma once

#include <QHash>
#include <QList>
#include <QPolygonF>
#include <QWidget>

class QAbstractState;
class QHistoryState;
class QLabel;
class QPushButton;
class QState;
class QStateMachine;
class StateDiagram;

class Widget : public QWidget {
    Q_OBJECT
public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private:
    void initGui();
    void bindConnections();
    void initStateMachine();

    // Each helper creates one part of the machine and its picture in the
    // diagram, so the two cannot drift apart.
    QState *addGroup(QState *parent, const QString &name, const QRectF &rect);
    QState *addLeaf(QState *parent, const QString &name, const QRectF &rect);
    // Call this after all states inside parent have been added.
    QHistoryState *addHistory(QState *parent, bool deep,
                              QAbstractState *defaultState,
                              const QPointF &center);
    void addTransition(QState *source, QPushButton *button,
                       QAbstractState *target, const QPolygonF &path,
                       const QString &label = {},
                       const QPointF &labelCenter = {});
    // Only these buttons are enabled while the state is active.
    void enableButtons(QState *state, const QList<QPushButton *> &enabled);

    QStateMachine *m_stateMachine;
    StateDiagram *m_diagram;
    QPushButton *m_btnNext;
    QPushButton *m_btnSwitch;
    QPushButton *m_btnOpenSettings;
    QPushButton *m_btnCloseSettings;
    QPushButton *m_btnPause;
    QPushButton *m_btnResumeShallow;
    QPushButton *m_btnResumeDeep;
    QPushButton *m_btnRestart;
    QLabel *m_label;

    // The state each history state will remember if its parent is left now.
    QHash<const QHistoryState *, QString> m_lastExited;
};
