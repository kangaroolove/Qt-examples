#include "Widget.h"

#include <QHBoxLayout>
#include <QHistoryState>
#include <QLabel>
#include <QPushButton>
#include <QSignalTransition>
#include <QState>
#include <QStateMachine>
#include <QStringList>
#include <QVBoxLayout>

#include "StateDiagram.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent), m_stateMachine(new QStateMachine(this)) {
    initGui();
    initStateMachine();
    bindConnections();
    m_stateMachine->start();
}

Widget::~Widget() {}

void Widget::initGui() {
    setWindowTitle("State machine with several history states");

    m_btnNext = new QPushButton("Next", this);
    m_btnSwitch = new QPushButton("Switch mode", this);
    m_btnOpenSettings = new QPushButton("Open settings", this);
    m_btnCloseSettings = new QPushButton("Close settings", this);
    m_btnPause = new QPushButton("Pause", this);
    m_btnResumeShallow = new QPushButton("Resume (H)", this);
    m_btnResumeDeep = new QPushButton("Resume (H*)", this);
    m_btnRestart = new QPushButton("Restart", this);

    auto buttonLayout = new QHBoxLayout();
    for (auto button : {m_btnNext, m_btnSwitch, m_btnOpenSettings,
                        m_btnCloseSettings, m_btnPause, m_btnResumeShallow,
                        m_btnResumeDeep, m_btnRestart}) {
        buttonLayout->addWidget(button);
    }

    m_label = new QLabel(this);
    m_diagram = new StateDiagram({1100, 520}, this);

    auto hint = new QLabel(
        "Blue: active states. Orange: last transition. "
        "H (shallow history) restores only the direct child of its group; "
        "H* (deep history) restores the exact innermost state. "
        "The text under each one is where it leads now.",
        this);
    hint->setWordWrap(true);

    auto mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(m_label);
    mainLayout->addWidget(m_diagram, 1);
    mainLayout->addLayout(buttonLayout);
    mainLayout->addWidget(hint);
}

void Widget::bindConnections() {
    // Starting a machine also clears its history states. stop() is
    // asynchronous, so start again only once the machine reports it stopped.
    connect(m_btnRestart, &QPushButton::clicked, m_stateMachine,
            &QStateMachine::stop);
    connect(m_stateMachine, &QStateMachine::stopped, this, [this] {
        m_lastExited.clear();
        m_diagram->reset();
        m_stateMachine->start();
    });
}

void Widget::initStateMachine() {
    // Working
    //   Capture:  Idle, Live, Frozen        + shallow history
    //   Review:   Browse, Measure, Annotate + shallow history
    //   + shallow history and deep history over both modes
    // Settings:   General, Display, Network + shallow history
    // Paused
    auto working = addGroup(nullptr, "Working", {20, 20, 700, 430});

    auto capture = addGroup(working, "Capture", {40, 90, 580, 140});
    auto idle = addLeaf(capture, "Idle", {80, 140, 90, 46});
    auto live = addLeaf(capture, "Live", {215, 140, 90, 46});
    auto frozen = addLeaf(capture, "Frozen", {350, 140, 90, 46});

    auto review = addGroup(working, "Review", {40, 295, 580, 140});
    auto browse = addLeaf(review, "Browse", {80, 345, 90, 46});
    auto measure = addLeaf(review, "Measure", {215, 345, 90, 46});
    auto annotate = addLeaf(review, "Annotate", {350, 345, 90, 46});

    auto paused = addLeaf(nullptr, "Paused", {870, 40, 150, 80});

    auto settings = addGroup(nullptr, "Settings", {850, 240, 230, 260});
    auto general = addLeaf(settings, "General", {950, 280, 90, 46});
    auto display = addLeaf(settings, "Display", {950, 355, 90, 46});
    auto network = addLeaf(settings, "Network", {950, 430, 90, 46});

    m_stateMachine->setInitialState(working);
    working->setInitialState(capture);
    capture->setInitialState(idle);
    review->setInitialState(browse);
    settings->setInitialState(general);
    m_diagram->addInitialMarker({160, 55}, {160, 90});
    m_diagram->addInitialMarker({55, 163}, {80, 163});
    m_diagram->addInitialMarker({55, 368}, {80, 368});
    m_diagram->addInitialMarker({995, 257}, {995, 280});

    auto captureHistory = addHistory(capture, false, idle, {560, 163});
    auto reviewHistory = addHistory(review, false, browse, {560, 368});
    auto workingHistory = addHistory(working, false, capture, {670, 100});
    auto workingDeepHistory = addHistory(working, true, idle, {670, 210});
    auto settingsHistory = addHistory(settings, false, general, {895, 340});

    // "Next" cycles through the states of whichever group is active.
    addTransition(idle, m_btnNext, live, {{170, 163}, {215, 163}}, "Next",
                  {191, 152});
    addTransition(live, m_btnNext, frozen, {{305, 163}, {350, 163}}, "Next",
                  {326, 152});
    addTransition(frozen, m_btnNext, idle,
                  {{395, 186}, {395, 210}, {125, 210}, {125, 186}}, "Next",
                  {260, 200});
    addTransition(browse, m_btnNext, measure, {{170, 368}, {215, 368}}, "Next",
                  {191, 357});
    addTransition(measure, m_btnNext, annotate, {{305, 368}, {350, 368}},
                  "Next", {326, 357});
    addTransition(annotate, m_btnNext, browse,
                  {{395, 391}, {395, 415}, {125, 415}, {125, 391}}, "Next",
                  {260, 405});
    addTransition(general, m_btnNext, display, {{995, 326}, {995, 355}}, "Next",
                  {1014, 340});
    addTransition(display, m_btnNext, network, {{995, 401}, {995, 430}}, "Next",
                  {1014, 415});
    addTransition(network, m_btnNext, general,
                  {{1040, 453}, {1062, 453}, {1062, 303}, {1040, 303}});

    // Each mode comes back through its own history.
    addTransition(capture, m_btnSwitch, reviewHistory, {{560, 230}, {560, 352}},
                  "Switch mode", {604, 262});
    addTransition(review, m_btnSwitch, captureHistory,
                  {{490, 295}, {490, 163}, {544, 163}}, "Switch mode",
                  {446, 262});

    // Settings remembers its page. Closing it returns to the exact state.
    addTransition(working, m_btnOpenSettings, settingsHistory,
                  {{720, 340}, {879, 340}}, "Open settings", {785, 329});
    addTransition(settings, m_btnCloseSettings, workingDeepHistory,
                  {{850, 270}, {760, 270}, {760, 218}, {684, 218}},
                  "Close settings", {805, 259});

    // The same pause can be left through either kind of history.
    addTransition(working, m_btnPause, paused, {{720, 60}, {870, 60}}, "Pause",
                  {795, 49});
    addTransition(paused, m_btnResumeShallow, workingHistory,
                  {{870, 100}, {686, 100}}, "Resume (H)", {795, 89});
    addTransition(paused, m_btnResumeDeep, workingDeepHistory,
                  {{945, 120}, {945, 202}, {684, 202}}, "Resume (H*)",
                  {840, 191});

    enableButtons(working,
                  {m_btnNext, m_btnSwitch, m_btnOpenSettings, m_btnPause});
    enableButtons(settings, {m_btnNext, m_btnCloseSettings});
    enableButtons(paused, {m_btnResumeShallow, m_btnResumeDeep});
}

QState *Widget::addGroup(QState *parent, const QString &name,
                         const QRectF &rect) {
    auto state = new QState(parent ? parent : m_stateMachine);
    state->setObjectName(name);
    m_diagram->addState(state, name, rect, StateDiagram::StateKind::Group);
    connect(state, &QState::activeChanged, m_diagram, [this, state](bool on) {
        m_diagram->setActive(state, on);
    });
    return state;
}

QState *Widget::addLeaf(QState *parent, const QString &name,
                        const QRectF &rect) {
    auto state = new QState(parent ? parent : m_stateMachine);
    state->setObjectName(name);
    m_diagram->addState(state, name, rect, StateDiagram::StateKind::Leaf);
    connect(state, &QState::activeChanged, m_diagram, [this, state](bool on) {
        m_diagram->setActive(state, on);
    });

    QStringList path{name};
    // The machine is itself the root state, so stop there.
    for (auto group = parent; group && group != m_stateMachine;
         group = group->parentState()) {
        path.prepend(group->objectName());
    }
    state->assignProperty(m_label, "text",
                          "Current state: " + path.join(" / "));
    return state;
}

QHistoryState *Widget::addHistory(QState *parent, bool deep,
                                  QAbstractState *defaultState,
                                  const QPointF &center) {
    auto history = new QHistoryState(
        deep ? QHistoryState::DeepHistory : QHistoryState::ShallowHistory,
        parent);
    history->setDefaultState(defaultState);
    m_diagram->addHistory(history, center,
                          deep ? StateDiagram::HistoryKind::Deep
                               : StateDiagram::HistoryKind::Shallow,
                          defaultState->objectName());

    // QHistoryState does not expose what it recorded, so follow along for the
    // diagram. States exit from the inside out: when the parent exits, the
    // child that exited last is the one the history has recorded.
    const auto children = parent->findChildren<QState *>(
        deep ? Qt::FindChildrenRecursively : Qt::FindDirectChildrenOnly);
    for (auto child : children) {
        const bool leaf =
            child->findChildren<QState *>(Qt::FindDirectChildrenOnly).isEmpty();
        if (deep && !leaf) continue;
        connect(child, &QState::exited, this, [this, history, child] {
            m_lastExited[history] = child->objectName();
        });
    }
    connect(parent, &QState::exited, this, [this, history] {
        m_diagram->setRemembered(history, m_lastExited.value(history));
    });
    return history;
}

void Widget::addTransition(QState *source, QPushButton *button,
                           QAbstractState *target, const QPolygonF &path,
                           const QString &label, const QPointF &labelCenter) {
    auto transition =
        source->addTransition(button, &QPushButton::clicked, target);
    m_diagram->addTransition(transition, path, label, labelCenter);
    connect(transition, &QSignalTransition::triggered, m_diagram,
            [this, transition] { m_diagram->setLastTransition(transition); });
}

void Widget::enableButtons(QState *state, const QList<QPushButton *> &enabled) {
    for (auto button :
         {m_btnNext, m_btnSwitch, m_btnOpenSettings, m_btnCloseSettings,
          m_btnPause, m_btnResumeShallow, m_btnResumeDeep}) {
        state->assignProperty(button, "enabled", enabled.contains(button));
    }
}
