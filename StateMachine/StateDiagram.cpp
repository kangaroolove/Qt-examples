#include "StateDiagram.h"

#include <QLineF>
#include <QPainter>
#include <QPen>
#include <algorithm>

namespace {
constexpr qreal HistoryRadius = 16;
constexpr qreal ArrowLength = 9;

// Fixed colors, so the diagram looks the same in light and dark themes.
const QColor Background(0xff, 0xff, 0xff);
const QColor Border(0x9a, 0xa5, 0xb1);
const QColor Text(0x32, 0x3f, 0x4b);
const QColor Line(0x7b, 0x87, 0x94);
const QColor Active(0x1d, 0x6f, 0xd8);
const QColor ActiveGroupFill(0xe8, 0xf1, 0xfd);
const QColor Highlight(0xd9, 0x5f, 0x02);

void drawArrow(QPainter &painter, const QPolygonF &path, const QColor &color,
               qreal width) {
    painter.setPen(QPen(color, width));
    painter.setBrush(Qt::NoBrush);
    painter.drawPolyline(path);

    // Direction from the tip back along the last segment.
    QLineF back(path.last(), path.at(path.size() - 2));
    back.setLength(ArrowLength);
    QLineF left = back;
    QLineF right = back;
    left.setAngle(back.angle() + 25);
    right.setAngle(back.angle() - 25);

    painter.setPen(Qt::NoPen);
    painter.setBrush(color);
    painter.drawPolygon(QPolygonF{path.last(), left.p2(), right.p2()});
}

QRectF centeredRect(const QPointF &center, const QSizeF &size) {
    return {center.x() - size.width() / 2, center.y() - size.height() / 2,
            size.width(), size.height()};
}
}  // namespace

StateDiagram::StateDiagram(const QSizeF &canvasSize, QWidget *parent)
    : QWidget(parent), m_canvasSize(canvasSize) {
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void StateDiagram::addState(const QObject *key, const QString &name,
                            const QRectF &rect, StateKind kind) {
    m_states.append({key, name, rect, kind});
    update();
}

void StateDiagram::addHistory(const QObject *key, const QPointF &center,
                              HistoryKind kind, const QString &defaultTarget) {
    m_histories.append({key, center, kind, defaultTarget});
    update();
}

void StateDiagram::addTransition(const QObject *key, const QPolygonF &path,
                                 const QString &label,
                                 const QPointF &labelCenter) {
    Q_ASSERT(path.size() >= 2);
    m_transitions.append({key, path, label, labelCenter});
    update();
}

void StateDiagram::addInitialMarker(const QPointF &from, const QPointF &to) {
    m_initialMarkers.append(QLineF(from, to));
    update();
}

void StateDiagram::setActive(const QObject *key, bool active) {
    if (active) {
        m_active.insert(key);
    } else {
        m_active.remove(key);
    }
    update();
}

void StateDiagram::setRemembered(const QObject *historyKey,
                                 const QString &target) {
    m_remembered.insert(historyKey, target);
    update();
}

void StateDiagram::setLastTransition(const QObject *key) {
    m_lastTransition = key;
    update();
}

void StateDiagram::reset() {
    m_active.clear();
    m_remembered.clear();
    m_lastTransition = nullptr;
    update();
}

QSize StateDiagram::sizeHint() const { return m_canvasSize.toSize(); }

QSize StateDiagram::minimumSizeHint() const {
    return (m_canvasSize * 0.6).toSize();
}

void StateDiagram::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), Background);

    const qreal scale = std::min(width() / m_canvasSize.width(),
                                 height() / m_canvasSize.height());
    painter.translate((width() - m_canvasSize.width() * scale) / 2,
                      (height() - m_canvasSize.height() * scale) / 2);
    painter.scale(scale, scale);

    for (const auto &item : m_states) drawState(painter, item);
    for (const auto &marker : m_initialMarkers) {
        drawArrow(painter, {marker.p1(), marker.p2()}, Line, 1.2);
        painter.drawEllipse(marker.p1(), 4, 4);
    }
    // The last transition goes on top of the others.
    for (const auto &item : m_transitions) {
        if (item.key != m_lastTransition) drawTransition(painter, item);
    }
    for (const auto &item : m_transitions) {
        if (item.key == m_lastTransition) drawTransition(painter, item);
    }
    for (const auto &item : m_histories) drawHistory(painter, item);
}

void StateDiagram::drawState(QPainter &painter, const StateItem &item) const {
    const bool active = m_active.contains(item.key);
    const bool group = item.kind == StateKind::Group;

    QFont font = painter.font();
    font.setPixelSize(14);
    font.setBold(group || active);
    painter.setFont(font);

    QColor fill = Background;
    if (active) fill = group ? ActiveGroupFill : Active;
    painter.setPen(QPen(active ? Active : Border, active ? 2 : 1.2));
    painter.setBrush(fill);
    painter.drawRoundedRect(item.rect, 8, 8);

    if (group) {
        painter.setPen(active ? Active : Text);
        painter.drawText(item.rect.adjusted(12, 8, -12, -8),
                         Qt::AlignLeft | Qt::AlignTop, item.name);
    } else {
        painter.setPen(active ? Background : Text);
        painter.drawText(item.rect, Qt::AlignCenter, item.name);
    }
}

void StateDiagram::drawHistory(QPainter &painter,
                               const HistoryItem &item) const {
    QFont font = painter.font();
    font.setPixelSize(14);
    font.setBold(true);
    painter.setFont(font);

    painter.setPen(QPen(Text, 1.5));
    painter.setBrush(Background);
    painter.drawEllipse(item.center, HistoryRadius, HistoryRadius);
    painter.drawText(
        centeredRect(item.center, {2 * HistoryRadius, 2 * HistoryRadius}),
        Qt::AlignCenter, item.kind == HistoryKind::Deep ? "H*" : "H");

    // Until its group is left for the first time, a history state leads to its
    // default state. That is shown in gray.
    const bool visited = m_remembered.contains(item.key);
    font.setPixelSize(12);
    font.setBold(visited);
    painter.setFont(font);
    painter.setPen(visited ? Text : Line);
    painter.drawText(
        centeredRect(item.center + QPointF(0, HistoryRadius + 11), {100, 18}),
        Qt::AlignCenter,
        QStringLiteral("\u2192 ") +
            m_remembered.value(item.key, item.defaultTarget));
}

void StateDiagram::drawTransition(QPainter &painter,
                                  const TransitionItem &item) const {
    const bool last = item.key == m_lastTransition;
    const QColor color = last ? Highlight : Line;
    drawArrow(painter, item.path, color, last ? 2.5 : 1.2);

    QFont font = painter.font();
    font.setPixelSize(12);
    font.setBold(last);
    painter.setFont(font);
    painter.setPen(last ? Highlight : Text);
    painter.drawText(centeredRect(item.labelCenter, {140, 18}), Qt::AlignCenter,
                     item.label);
}
