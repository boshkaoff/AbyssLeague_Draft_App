#include "pickBox.hpp"

#include <wx/graphics.h>
#include <wx/font.h>
#include <wx/dcgraph.h>

#include "../../resources/resourceManager.hpp"

#include "../../ui_colors.h"

PickBox::PickBox()
    : m_state(PickBoxState::Inactive), m_is_ban(false), m_is_right(false)  // По умолчанию состояние "не активно"
{
    m_starBitmap = ResourceManager::GetStar();
}

void PickBox::SetState(PickBoxState state)
{
    m_state = state;
}

void PickBox::SetCharacterBitmap(const std::string& name)
{
    if (m_is_ban) {
        m_characterBitmap = ResourceManager::GetCharacterImageICO(name);
    }
    else {
        m_characterBitmap = ResourceManager::GetCharacterImage(name);
    }
    m_name_of_char = name;
}

void PickBox::Render(wxAutoBufferedPaintDC& dc,const wxPoint& position, const wxSize& size)
{
    if (m_state == PickBoxState::Inactive) {
        RenderInactiveState(dc, position, size);
    }
    else if (m_state == PickBoxState::Active && !m_is_ban) {
        RenderActiveState(dc, position, size);
    }
    else if (m_state == PickBoxState::Active && m_is_ban) {
        RenderBanActiveState(dc, position, size);
    }
    else if (m_state == PickBoxState::Action) {
        RenderActionState(dc, position, size);
    }
}

void PickBox::RenderInactiveState(wxAutoBufferedPaintDC& dc, const wxPoint& position, const wxSize& size)
{
    wxGraphicsContext* gc = wxGraphicsContext::Create(dc);
    if (!gc)
        return;

    // Рендерим закругленный прямоугольник для неактивного состояния
    gc->SetBrush(wxBrush(wxColour(19, 21, 27)));  // Светло-серый цвет
    gc->SetPen(wxColour(27, 30, 38));

    wxGraphicsPath path = gc->CreatePath();
    path.AddRoundedRectangle(position.x, position.y, size.x, size.y, 10);  // Закругленный прямоугольник
    gc->FillPath(path);
    gc->StrokePath(path); 

    int starSize = 45; 
    int starX = position.x + (size.x - starSize) / 2; 
    int starY = position.y + (size.y - starSize) / 2;
    gc->DrawBitmap(m_starBitmap, starX+1, starY, starSize, starSize);

    delete gc;
}

void PickBox::RenderActiveState(wxAutoBufferedPaintDC& dc, const wxPoint& position, const wxSize& size)
{
    wxGraphicsContext* gc = wxGraphicsContext::Create(dc);
    if (!gc)
        return;

    // Рендерим закругленный прямоугольник для активного состояния
    gc->SetBrush(wxBrush(wxColour(19, 21, 27)));  // Светло-серый цвет
    gc->SetPen(wxColour(27, 30, 38));

    wxGraphicsPath path = gc->CreatePath();
    path.AddRoundedRectangle(position.x, position.y, size.x, size.y, 10);

    gc->StrokePath(path);
    gc->FillPath(path);

    // Устанавливаем обрезку
    gc->Clip(position.x-1, position.y-1, size.x+2, size.y+2);

    // Рисуем изображение персонажа, если оно установлено
    if (m_characterBitmap.IsOk()) {
        gc->DrawBitmap(m_characterBitmap, position.x, position.y, size.x, size.y + 8);
    }

    gc->SetBrush(wxBrush(wxColour(48, 49, 71, 255)));
    gc->SetPen(wxPen(wxColour(30, 37, 49), 3));

    int size_of_const_box = 25;
    int x_pos_const, y_pos_const;
    if (m_is_right) {
        x_pos_const = position.x;
        y_pos_const = position.y + size.y - size_of_const_box;
    }
    else {
        x_pos_const = position.x + size.x - size_of_const_box;
        y_pos_const = position.y + size.y - size_of_const_box;
    }

    if (m_consts >= 0) {
        gc->DrawRoundedRectangle(x_pos_const, y_pos_const, size_of_const_box, size_of_const_box, 5);

        // Устанавливаем шрифт
        wxFont font(12, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_EXTRABOLD, false, "Noto Sans JP");
        if (!font.IsOk()) {
            wxLogError("Шрифт Noto Sans JP не найден или не поддерживается.");
            return;
        }
        dc.SetFont(font);

        // Устанавливаем цвет текста
        dc.SetTextForeground(*wxWHITE);

        // Получаем размер текста
        wxString text = std::to_string(m_consts);
        wxSize textSize = dc.GetTextExtent(text);

        // Вычисляем позиции текста для центрирования
        int centeredX = x_pos_const + (size_of_const_box - textSize.GetWidth()) / 2;
        int centeredY = y_pos_const + (size_of_const_box - textSize.GetHeight()) / 2;

        // Рисуем текст
        dc.DrawText(text, centeredX, centeredY);
    }

    gc->SetBrush(wxBrush(wxColour(0, 0, 0, 0)));
    gc->SetPen(wxPen(al_colors::BACKGROUND_COLOR, 4));
    gc->DrawRoundedRectangle(position.x-2, position.y-2, size.x+5, size.y+5, 13);
    gc->DrawRectangle(position.x-1, position.y-1, 2, 2);

    gc->SetBrush(wxBrush(wxColour(0, 0, 0, 0)));
    gc->SetPen(wxPen(wxColour(30, 37, 49), 3));
    gc->DrawRoundedRectangle(position.x, position.y, size.x, size.y, 10);

    gc->ResetClip();
}

void PickBox::RenderBanActiveState(wxAutoBufferedPaintDC& dc, const wxPoint& position, const wxSize& size)
{
    wxGraphicsContext* gc = wxGraphicsContext::Create(dc);
    if (!gc)
        return;

    // Рендерим закругленный прямоугольник для активного состояния
    gc->SetBrush(wxBrush(wxColour(19, 21, 27)));  // Светло-серый цвет
    gc->SetPen(wxColour(27, 30, 38));

    wxGraphicsPath path = gc->CreatePath();
    path.AddRoundedRectangle(position.x, position.y, size.x, size.y, 10);

    gc->StrokePath(path);
    gc->FillPath(path);

    // Устанавливаем обрезку
    gc->Clip(position.x - 1, position.y - 1, size.x + 2, size.y + 2);

    // Рисуем изображение персонажа, если оно установлено
    if (m_characterBitmap.IsOk()) {
        wxImage characterImage = m_characterBitmap.ConvertToImage();
        wxImage resizedImage = characterImage.Rescale(size.y, size.y, wxIMAGE_QUALITY_HIGH);
        wxBitmap resizedBitmap(resizedImage);
        gc->DrawBitmap(resizedBitmap, position.x, position.y, size.y, size.y);
    }

    int size_of_const_box = 15;
    int x_pos_const, y_pos_const;
    if (m_is_right) {
        x_pos_const = position.x;
        y_pos_const = position.y + size.y - size_of_const_box;
    }
    else {
        x_pos_const = position.x + size.x - size_of_const_box;
        y_pos_const = position.y + size.y - size_of_const_box;
    }

    gc->SetBrush(wxBrush(wxColour(48, 49, 71, 255)));
    gc->SetPen(wxPen(wxColour(30, 37, 49), 2));

    if (m_consts >= 0) {
        gc->DrawRoundedRectangle(x_pos_const, y_pos_const, size_of_const_box, size_of_const_box, 5);
        // Устанавливаем шрифт
        wxFont font(7, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_EXTRABOLD, false, "Noto Sans JP");
        if (!font.IsOk()) {
            wxLogError("Шрифт Noto Sans JP не найден или не поддерживается.");
            return;
        }
        dc.SetFont(font);

        // Устанавливаем цвет текста
        dc.SetTextForeground(*wxWHITE);

        // Получаем размер текста
        wxString text = std::to_string(m_consts);
        wxSize textSize = dc.GetTextExtent(text);

        // Вычисляем позиции текста для центрирования
        int centeredX = x_pos_const + (size_of_const_box - textSize.GetWidth()) / 2;
        int centeredY = y_pos_const + (size_of_const_box - textSize.GetHeight()) / 2;

        // Рисуем текст
        dc.DrawText(text, centeredX, centeredY);
    }

    gc->SetBrush(wxBrush(wxColour(0, 0, 0, 0)));
    gc->SetPen(wxPen(al_colors::BACKGROUND_COLOR, 4));
    gc->DrawRoundedRectangle(position.x - 2, position.y - 2, size.x + 5, size.y + 5, 13);
    gc->DrawRectangle(position.x - 1, position.y - 1, 2, 2);

    gc->SetBrush(wxBrush(wxColour(0, 0, 0, 0)));
    gc->SetPen(wxPen(wxColour(30, 37, 49), 3));
    gc->DrawRoundedRectangle(position.x, position.y, size.x, size.y, 10);

    gc->ResetClip();
}

void PickBox::RenderActionState(wxAutoBufferedPaintDC& dc, const wxPoint& position, const wxSize& size)
{
    wxGraphicsContext* gc = wxGraphicsContext::Create(dc);
    if (!gc)
        return;

    wxGraphicsPath path = gc->CreatePath();

    const int numIterations = 14;  // Количество итераций для свечения
    const int maxGlowOffset = 7;  // Максимальный размер свечения

    for (int i = 0; i < numIterations; ++i)
    {
        double factor = static_cast<double>(i) / numIterations;  // Коэффициент для уменьшения альфа-канала и смещения
        int offset = static_cast<int>(maxGlowOffset * factor);  // Увеличение радиуса свечения
        int alpha = static_cast<int>(20 * (1.0 - factor));  // Плавное уменьшение прозрачности (альфа)

        wxColour glowColor(48, 49, 71, alpha);  // Цвет свечения с уменьшением прозрачности
        gc->SetBrush(wxBrush(glowColor));

        // Создание пути для увеличенного закругленного прямоугольника
        wxGraphicsPath glowPath = gc->CreatePath();
        glowPath.AddRoundedRectangle(
            position.x - offset, position.y - offset,  // Смещение за границы основного объекта
            size.x + 2 * offset, size.y + 2 * offset,  // Увеличенный размер
            10 + offset);  // Увеличенный радиус закругления
        gc->FillPath(glowPath);
    }

    // Рендерим закругленный прямоугольник для неактивного состояния
    gc->SetBrush(wxBrush(wxColour(19, 21, 27)));  // Светло-серый цвет
    gc->SetPen(wxColour(27, 30, 38));
    path.AddRoundedRectangle(position.x, position.y, size.x, size.y, 10);  // Закругленный прямоугольник
    gc->FillPath(path);
    gc->StrokePath(path);

    int starSize = 45;
    int starX = position.x + (size.x - starSize) / 2;
    int starY = position.y + (size.y - starSize) / 2;
    gc->DrawBitmap(m_starBitmap, starX + 1, starY, starSize, starSize);

    delete gc;
}
