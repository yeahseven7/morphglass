/*
    SPDX-FileCopyrightText: 2026 MorphGlass contributors
    SPDX-License-Identifier: GPL-3.0-or-later
*/
#pragma once

#include "effect/effect.h"
#include "effect/effectwindow.h"

#include <QAction>
#include <QList>
#include <QPointer>
#include <memory>

namespace KWin
{
class OffscreenQuickScene;

class MorphGlassEffect final : public Effect
{
    Q_OBJECT
public:
    MorphGlassEffect();
    ~MorphGlassEffect() override;
    void prePaintScreen(ScreenPrePaintData &data) override;
    void grabbedKeyboardEvent(QKeyEvent *event) override;
    bool blocksDirectScanout() const override;

private:
    void toggle();
    void closeOverlay();
    void refreshWindows();
    void activateSelectedWindow();

    std::unique_ptr<QAction> m_toggleAction;
    std::unique_ptr<OffscreenQuickScene> m_scene;
    QList<QPointer<EffectWindow>> m_windows;
    int m_selectedIndex = 0;
    bool m_visible = false;
};
} // namespace KWin
