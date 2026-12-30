/*
    SPDX-FileCopyrightText: 2026 MorphGlass contributors
    SPDX-License-Identifier: GPL-3.0-or-later
*/
#pragma once

#include "effect/effect.h"
#include "effect/offscreenquickview.h"

#include <QAction>
#include <memory>

namespace KWin
{
class MorphGlassEffect final : public Effect
{
    Q_OBJECT
public:
    MorphGlassEffect();
    ~MorphGlassEffect() override;
    void prePaintScreen(ScreenPrePaintData &data) override;
    bool blocksDirectScanout() const override;
private:
    void toggle();
    std::unique_ptr<QAction> m_toggleAction;
    std::unique_ptr<OffscreenQuickScene> m_scene;
    bool m_visible = false;
};
} // namespace KWin
