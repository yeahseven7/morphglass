/*
    SPDX-FileCopyrightText: 2026 MorphGlass contributors
    SPDX-License-Identifier: GPL-3.0-or-later
*/
#include "morphglass.h"

#include "core/output.h"
#include "core/renderbackend.h"
#include "core/renderviewport.h"
#include "effect/effecthandler.h"

#include <KGlobalAccel>
#include <QKeySequence>

namespace KWin
{
MorphGlassEffect::MorphGlassEffect()
{
    m_toggleAction = std::make_unique<QAction>();
    m_toggleAction->setObjectName(QStringLiteral("MorphGlassToggle"));
    m_toggleAction->setText(QStringLiteral("Toggle MorphGlass overlay"));
    KGlobalAccel::setGlobalShortcut(m_toggleAction.get(),
                                    QKeySequence(Qt::META | Qt::CTRL | Qt::Key_M));
    connect(m_toggleAction.get(), &QAction::triggered, this, &MorphGlassEffect::toggle);
}

MorphGlassEffect::~MorphGlassEffect() = default;

void MorphGlassEffect::toggle()
{
    m_visible = !m_visible;
    if (m_visible && !m_scene) {
        m_scene = std::make_unique<OffscreenQuickScene>();
        m_scene->setAutomaticRepaint(false);
        m_scene->setAutomaticFrame(false);
        m_scene->loadFromModule(QStringLiteral("org.kde.kwin.morphglass"),
                                QStringLiteral("Main"), {});
        if (!m_scene->rootItem()) {
            m_scene.reset();
            m_visible = false;
            return;
        }
    } else if (!m_visible) {
        m_scene.reset();
    }
    effects->addRepaintFull();
}

void MorphGlassEffect::prePaintScreen(ScreenPrePaintData &data)
{
    effects->prePaintScreen(data);
    if (!m_visible || !m_scene || !data.frame || !data.view) {
        return;
    }
    const QRect viewport = data.view->viewport();
    const int panelWidth = std::max(1, std::min(520, viewport.width() - 48));
    m_scene->setGeometry(QRect(viewport.x() + (viewport.width() - panelWidth) / 2,
                               viewport.y() + 32, panelWidth, 176));
    m_scene->update(data.frame);
}

bool MorphGlassEffect::blocksDirectScanout() const
{
    return false;
}
} // namespace KWin

#include "moc_morphglass.cpp"
