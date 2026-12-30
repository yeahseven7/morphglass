/*
    SPDX-FileCopyrightText: 2026 MorphGlass contributors
    SPDX-License-Identifier: GPL-3.0-or-later
*/
#include "morphglass.h"

#include "core/output.h"
#include "effect/effecthandler.h"
#include "effect/effectwindow.h"
#include "effect/offscreenquickview.h"

#include <KGlobalAccel>
#include <QAction>
#include <QKeyEvent>
#include <QKeySequence>
#include <QQuickItem>
#include <QVariantList>
#include <QVariantMap>

#include <algorithm>

namespace KWin
{
MorphGlassEffect::MorphGlassEffect()
{
    m_toggleAction = std::make_unique<QAction>();
    m_toggleAction->setObjectName(QStringLiteral("MorphGlassToggle"));
    m_toggleAction->setText(QStringLiteral("Toggle MorphGlass window overview"));
    KGlobalAccel::setGlobalShortcut(m_toggleAction.get(),
                                    QKeySequence(Qt::META | Qt::CTRL | Qt::Key_M));
    connect(m_toggleAction.get(), &QAction::triggered, this, &MorphGlassEffect::toggle);
}

MorphGlassEffect::~MorphGlassEffect()
{
    if (m_visible) {
        effects->ungrabKeyboard();
    }
}

void MorphGlassEffect::toggle()
{
    if (m_visible) {
        closeOverlay();
        return;
    }

    m_scene = std::make_unique<OffscreenQuickScene>();
    m_scene->setAutomaticRepaint(false);
    m_scene->setAutomaticFrame(false);
    m_scene->loadFromModule(QStringLiteral("org.kde.kwin.morphglass"),
                            QStringLiteral("Main"), {});
    if (!m_scene->rootItem()) {
        m_scene.reset();
        return;
    }

    m_scene->show();
    refreshWindows();
    if (!effects->grabKeyboard(this)) {
        m_scene.reset();
        return;
    }

    m_visible = true;
    effects->addRepaintFull();
}

void MorphGlassEffect::closeOverlay()
{
    if (!m_visible) {
        return;
    }
    m_visible = false;
    effects->ungrabKeyboard();
    m_scene.reset();
    m_windows.clear();
    effects->addRepaintFull();
}

void MorphGlassEffect::refreshWindows()
{
    m_windows.clear();
    QVariantList windowData;
    const auto activeWindow = effects->activeWindow();

    const auto stackingOrder = effects->stackingOrder();
    for (auto it = stackingOrder.crbegin(); it != stackingOrder.crend(); ++it) {
        EffectWindow *window = *it;
        if (!window || window->isDeleted() || !window->isManaged()
            || !window->acceptsFocus() || window->isSkipSwitcher()
            || (!window->isOnCurrentDesktop() && !window->isOnAllDesktops())
            || (!window->isNormalWindow() && !window->isDialog())) {
            continue;
        }

        m_windows.append(window);
        QVariantMap item;
        item.insert(QStringLiteral("title"),
                    window->caption().isEmpty() ? QStringLiteral("Untitled window") : window->caption());
        item.insert(QStringLiteral("application"),
                    window->windowClass().isEmpty() ? QStringLiteral("Application") : window->windowClass());
        item.insert(QStringLiteral("minimized"), window->isMinimized());
        item.insert(QStringLiteral("active"), window == activeWindow);
        windowData.append(item);
    }

    m_selectedIndex = 0;
    for (qsizetype i = 0; i < m_windows.size(); ++i) {
        if (m_windows.at(i) == activeWindow) {
            m_selectedIndex = int(i);
            break;
        }
    }

    m_scene->rootItem()->setProperty("windows", windowData);
    m_scene->rootItem()->setProperty("selectedIndex", m_selectedIndex);
}

void MorphGlassEffect::activateSelectedWindow()
{
    if (m_selectedIndex < 0 || m_selectedIndex >= m_windows.size()) {
        closeOverlay();
        return;
    }

    EffectWindow *window = m_windows.at(m_selectedIndex);
    if (window && !window->isDeleted()) {
        if (window->isMinimized()) {
            window->unminimize();
        }
        effects->activateWindow(window);
    }
    closeOverlay();
}

void MorphGlassEffect::grabbedKeyboardEvent(QKeyEvent *event)
{
    if (!m_visible || !event || event->type() != QEvent::KeyPress) {
        return;
    }

    const int count = m_windows.size();
    const int columns = 3;
    int nextIndex = m_selectedIndex;

    if (event->key() == Qt::Key_Escape
        || (event->key() == Qt::Key_M
            && event->modifiers() == (Qt::META | Qt::CTRL))) {
        closeOverlay();
        event->accept();
        return;
    }

    switch (event->key()) {
    case Qt::Key_Left:
        nextIndex = std::max(0, m_selectedIndex - 1);
        break;
    case Qt::Key_Right:
        nextIndex = std::min(count - 1, m_selectedIndex + 1);
        break;
    case Qt::Key_Up:
        nextIndex = std::max(0, m_selectedIndex - columns);
        break;
    case Qt::Key_Down:
        nextIndex = std::min(count - 1, m_selectedIndex + columns);
        break;
    case Qt::Key_Return:
    case Qt::Key_Enter:
        activateSelectedWindow();
        event->accept();
        return;
    default:
        event->ignore();
        return;
    }

    if (count > 0) {
        m_selectedIndex = nextIndex;
        m_scene->rootItem()->setProperty("selectedIndex", m_selectedIndex);
        effects->addRepaintFull();
    }
    event->accept();
}

void MorphGlassEffect::prePaintScreen(ScreenPrePaintData &data)
{
    effects->prePaintScreen(data);
    if (!m_visible || !m_scene || !data.frame || !data.screen) {
        return;
    }

    const QRect viewport = data.screen->geometry();
    const int width = std::max(1, viewport.width() - 64);
    const int height = std::max(1, viewport.height() - 64);
    m_scene->setGeometry(QRect(viewport.x() + 32, viewport.y() + 32, width, height));
    m_scene->update(data.frame);
}

bool MorphGlassEffect::blocksDirectScanout() const
{
    return false;
}
} // namespace KWin

#include "moc_morphglass.cpp"
