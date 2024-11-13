#include "pickBox.hpp"
#include "../../resources/resourceManager.hpp"

PickBox::PickBox()
    : m_state(PickBoxState::Inactive)  // По умолчанию состояние "не активно"
{
    m_starBitmap = ResourceManager::GetStar();
}

void PickBox::SetState(PickBoxState state)
{
    m_state = state;
}

void PickBox::SetCharacterBitmap(const std::string& name)
{
    m_characterBitmap = ResourceManager::GetCharacterImage(name);
    m_name_of_char = name;
}

void PickBox::Render(wxGraphicsContext* gc, const wxPoint& position, const wxSize& size)
{
    if (m_state == PickBoxState::Inactive) {
        RenderInactiveState(gc, position, size);
    }
    else if (m_state == PickBoxState::Active) {
        RenderActiveState(gc, position, size);
    }
}

void PickBox::RenderInactiveState(wxGraphicsContext* gc, const wxPoint& position, const wxSize& size)
{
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
}

void PickBox::RenderActiveState(wxGraphicsContext* gc, const wxPoint& position, const wxSize& size)
{
    // Рендерим закругленный прямоугольник для активного состояния
    gc->SetBrush(*wxWHITE_BRUSH);
    gc->SetPen(wxPen(*wxBLACK, 2));

    wxGraphicsPath path = gc->CreatePath();
    path.AddRoundedRectangle(position.x, position.y, size.x, size.y, 10);

    gc->StrokePath(path);
    gc->FillPath(path);

    // Рендерим битмап персонажа, если он установлен
    if (m_characterBitmap.IsOk()) {
        wxSize charSize(80, 80);  // Размер изображения персонажа
        wxPoint charPosition(position.x + (size.x - charSize.x) / 2, position.y + (size.y - charSize.y) / 2);
        gc->DrawBitmap(m_characterBitmap, charPosition.x, charPosition.y, charSize.x, charSize.y);
    }

    // Добавляем рендер текста "Picked"
    gc->SetFont(wxFont(12, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD), *wxBLACK);
    gc->DrawText(m_name_of_char, position.x + 10, position.y + size.y - 20);
}
