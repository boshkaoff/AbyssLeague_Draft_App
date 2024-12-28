#include "player2.hpp"

#include <wx/graphics.h>
#include <wx/font.h>
#include <wx/dcgraph.h>

#include "../../methods_id.h"
#include "../../panels_id.h"

#include "../../resources/resourceManager.hpp"

PlayerBadge2::PlayerBadge2() : m_active(false)
{

}

void PlayerBadge2::Render(wxAutoBufferedPaintDC& dc, const wxPoint& position, const wxSize& size, const wxString& playerName)
{
    wxGraphicsRenderer* renderer = wxGraphicsRenderer::GetDirect2DRenderer();
    if (!renderer)
    {
        renderer = wxGraphicsRenderer::GetGDIPlusRenderer();
    }
    wxGraphicsContext* gc = renderer->CreateContext(dc);

    // Glow effect if active
    if (m_active)
    {
        const int numIterations = 20;  // Количество итераций для свечения
        const int maxGlowOffset = 15;  // Максимальный размер свечения

        for (int i = 0; i < numIterations; ++i)
        {
            double factor = static_cast<double>(i) / numIterations;  // Коэффициент для уменьшения альфа-канала и смещения
            int offset = static_cast<int>(maxGlowOffset * factor);  // Увеличение радиуса свечения
            int alpha = static_cast<int>(20 * (1.0 - factor));  // Плавное уменьшение прозрачности (альфа)

            wxColour glowColor(222, 70, 85, alpha);  // Цвет свечения с уменьшением прозрачности
            gc->SetBrush(wxBrush(glowColor));

            // Создание пути для увеличенного закругленного прямоугольника
            wxGraphicsPath glowPath = gc->CreatePath();
            glowPath.AddRoundedRectangle(
                position.x - offset, position.y - offset,  // Смещение за границы основного объекта
                size.x + 2 * offset, size.y + 2 * offset,  // Увеличенный размер
                10 + offset);  // Увеличенный радиус закругления
            gc->FillPath(glowPath);
        }
    }

    gc->SetBrush(wxBrush(wxColour(222, 70, 85)));

    // Main rounded rectangle path
    wxGraphicsPath path = gc->CreatePath();
    path.AddRoundedRectangle(position.x, position.y, size.x, size.y, 10);
    gc->FillPath(path);
    gc->StrokePath(path);

    wxFont font(16, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_EXTRABOLD, false, wxT("Noto Sans JP"));
    gc->SetFont(font, wxColour(255,255,255, 255));

    wxDouble textWidth, textHeight;
    gc->GetTextExtent(playerName, &textWidth, &textHeight);
    int textX = position.x + size.x - 38 - textWidth;
    int textY = position.y + (size.y - textHeight) / 2 + 4;
    gc->DrawText(playerName, textX, textY);

    delete gc;
}


void PlayerBadge2::SetActive(const bool active)
{
    m_active = active;
    wxWindow* panel = wxWindow::FindWindowById(al_id_panel::MAIN_PANEL);
    if (panel)
    {
        wxCommandEvent buttonEvent(wxEVT_COMMAND_BUTTON_CLICKED, al_id::MAIN_PANEL_REFRESH);
        wxPostEvent(panel, buttonEvent);
    }
}
