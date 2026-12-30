#pragma once

#include <QHash>
#include <QList>
#include <QPolygonF>
#include <QRectF>
#include <QSet>
#include <QString>
#include <QWidget>

// Draws a state chart and highlights the active states, the transition that
// fired last and what every history state remembers.
//
// The widget knows nothing about QStateMachine: each item is identified by the
// QObject it stands for, and the owner reports changes through the setters.
// All coordinates are in a fixed logical canvas that is scaled to the widget.
class StateDiagram : public QWidget {
    Q_OBJECT
public:
    enum class StateKind { Group, Leaf };
    enum class HistoryKind { Shallow, Deep };

    explicit StateDiagram(const QSizeF &canvasSize, QWidget *parent = nullptr);

    // Add outer states before the states nested in them.
    void addState(const QObject *key, const QString &name, const QRectF &rect,
                  StateKind kind);
    void addHistory(const QObject *key, const QPointF &center, HistoryKind kind,
                    const QString &defaultTarget);
    void addTransition(const QObject *key, const QPolygonF &path,
                       const QString &label = {},
                       const QPointF &labelCenter = {});
    // The dot and arrow that mark the initial state of a group.
    void addInitialMarker(const QPointF &from, const QPointF &to);

    void setActive(const QObject *key, bool active);
    void setRemembered(const QObject *historyKey, const QString &target);
    void setLastTransition(const QObject *key);
    // Forgets everything that happened, but keeps the items.
    void reset();

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    struct StateItem {
        const QObject *key;
        QString name;
        QRectF rect;
        StateKind kind;
    };
    struct HistoryItem {
        const QObject *key;
        QPointF center;
        HistoryKind kind;
        QString defaultTarget;
    };
    struct TransitionItem {
        const QObject *key;
        QPolygonF path;
        QString label;
        QPointF labelCenter;
    };

    void drawState(QPainter &painter, const StateItem &item) const;
    void drawHistory(QPainter &painter, const HistoryItem &item) const;
    void drawTransition(QPainter &painter, const TransitionItem &item) const;

    QSizeF m_canvasSize;
    QList<StateItem> m_states;
    QList<HistoryItem> m_histories;
    QList<TransitionItem> m_transitions;
    QList<QLineF> m_initialMarkers;

    QSet<const QObject *> m_active;
    QHash<const QObject *, QString> m_remembered;
    const QObject *m_lastTransition = nullptr;
};
