#include "Button.hpp"
#include <wx/font.h>
#include <wx/fontenum.h>
#include "wx/graphics.h"
#include <wx/overlay.h>

// Добавляем уникальный идентификатор для таймера
enum {
    ID_MAIN_TIMER = 22220,
    ID_REENABLE_TIMER = 22221
    // Другие идентификаторы
};

wxBEGIN_EVENT_TABLE(CustomButton, wxWindow) // Заменили wxPanel на wxWindow
EVT_PAINT(CustomButton::OnPaint)
EVT_ENTER_WINDOW(CustomButton::OnMouseEnter)
EVT_LEAVE_WINDOW(CustomButton::OnMouseLeave)
EVT_LEFT_DOWN(CustomButton::OnMouseClick)
EVT_LEFT_UP(CustomButton::OnMouseClick)
EVT_TIMER(ID_MAIN_TIMER, CustomButton::OnTimer)
EVT_TIMER(ID_REENABLE_TIMER, CustomButton::OnReenableTimer)
wxEND_EVENT_TABLE()

CustomButton::CustomButton(wxWindow* parent, wxWindowID id, const wxString& label, const wxPoint& pos, const wxSize& size, const wxColour& buttonColor, const wxColour& textColor, const int fontSize, const wxColour& shitColor)
    : wxWindow(parent, id, pos, size, wxBORDER_NONE | wxFRAME_SHAPED), // Используем wxWindow
    label(label), isHovered(false),
    isPressed(false), shitColor(shitColor), t_alpha(0), isSpecial(false), is_reenable(false)
{
    this->buttonColor = buttonColor;
    this->textColor = textColor;
    this->fontSize = fontSize;
    this->fontWeight = wxFONTWEIGHT_NORMAL; // Устанавливаем начальное значение fontWeight
    SetBackgroundStyle(wxBG_STYLE_PAINT); // Включаем поддержку двойной буферизации

    isFade = true;
    m_timer.SetOwner(this, ID_MAIN_TIMER);

    m_reenableTimer.SetOwner(this, ID_REENABLE_TIMER);
}

void CustomButton::FadeIn()
{
    t_alpha = 0;
    m_timer.Start(100); // Запускаем таймер с интервалом 10 мс
}

void CustomButton::FadeOut()
{
    t_alpha = 255;
    m_timer.Start(100); // Запускаем таймер с интервалом 10 мс
}

void CustomButton::ForSpecial()
{
    isSpecial = true;
}

void CustomButton::NoFades()
{
    isFade = false;
}

void CustomButton::SetStroke(const wxColour strokeColor)
{
    this->strokeColor = strokeColor;
    isStroke = true;
}

void CustomButton::SetLabel(const wxString& label)
{
    if (this->label != label)
    {
        this->label = label;
        Refresh();
    }
}

wxString CustomButton::GetLabel() const
{
    return label;
}

void CustomButton::SetFontStyle(const wxFontWeight fontWeight)
{
    if (this->fontWeight != fontWeight)
    {
        this->fontWeight = fontWeight;
        Refresh();
    }
}

void CustomButton::SetFontColor(const wxColour fontColor)
{
    if (this->textColor != fontColor)
    {
        this->textColor = fontColor;
        Refresh();
    }
}

void CustomButton::SetPicture(const wxBitmap bitmap)
{
    if (bitmap.IsOk())
    {
        buttonPicture = bitmap;
        Refresh();
    }
    else
    {
        wxLogError("Failed to load image");
    }
}

void CustomButton::OnPaint(wxPaintEvent& event)
{
    wxAutoBufferedPaintDC dc(this);
    wxGraphicsContext* gc = wxGraphicsContext::Create(dc);
    dc.Clear();

    wxSize size = GetClientSize();
    wxGraphicsPath path = gc->CreatePath();
    if (!gc)
    {
        wxLogError("Failed to create wxGraphicsContext");
        return;
    }

    double width = size.GetWidth();
    double height = size.GetHeight();

    // Включаем сглаживание
    gc->SetAntialiasMode(wxANTIALIAS_DEFAULT);

    // Сначала рисуем прямоугольник с фоном панели
    gc->SetBrush(wxBrush(shitColor));
    gc->DrawRectangle(0, 0, size.GetWidth(), size.GetHeight());

    if (isSpecial)
    {
        gc->SetBrush(wxColour(16, 18, 22));
        gc->DrawRectangle(0, 0, size.GetWidth(), 15);
    }

    path.AddRoundedRectangle(0, 0, size.GetWidth(), size.GetHeight(), 10);

    if (isFade) {
        if (isPressed)
        {
            gc->SetBrush(wxBrush(buttonColor.ChangeLightness(80)));
        }
        else if (isHovered)
        {
            gc->SetBrush(wxBrush(buttonColor.ChangeLightness(90)));
        }
        else
        {
            gc->SetBrush(wxBrush(buttonColor));
        }
    }

    gc->SetPen(*wxTRANSPARENT_PEN);
    gc->DrawPath(path);

    if (!label.IsEmpty())
    {
        // Используем wxDC для рисования текста
        wxFont font(fontSize, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, fontWeight, false, "Noto Sans JP");
        dc.SetFont(font);
        dc.SetTextForeground(textColor);

        // Измеряем текст для центрирования
        int textWidth, textHeight;
        dc.GetTextExtent(label, &textWidth, &textHeight);
        int textX = (size.GetWidth() - textWidth) / 2;
        int textY = (size.GetHeight() - textHeight) / 2;
        dc.DrawText(label, textX, textY);
    }

    if (buttonPicture.IsOk())
    {
        int picSize = size.GetHeight() - 15;
        int picX = (size.GetWidth()) / 2;
        int picY = (size.GetHeight()) / 2;
        gc->DrawBitmap(gc->CreateBitmap(buttonPicture), picX - (picSize / 2), picY - (picSize / 2), picSize, picSize);
    }

    gc->SetBrush(wxBrush(wxColour(19, 21, 27, t_alpha)));
    gc->DrawRoundedRectangle(0, 0, size.GetWidth(), size.GetHeight(), 0);

    if (isStroke)
    {
        gc->SetBrush(wxBrush(wxColour(0, 0, 0, 0)));
        gc->SetPen(wxPen(strokeColor, 1));
        gc->DrawRoundedRectangle(0, 0, width - 1, height - 1, 10);
    }

    // close rect

    gc->SetPen(wxPen(*wxTRANSPARENT_PEN));
    gc->SetBrush(wxBrush(wxColour(16, 18, 22, t_alpha)));
    gc->DrawRectangle(0, 0, width, height);

    delete gc;
}

void CustomButton::OnMouseEnter(wxMouseEvent& event)
{
    if (!isHovered)
    {
        isHovered = true;
        Refresh();
    }
    event.Skip();
}

void CustomButton::OnMouseLeave(wxMouseEvent& event)
{
    if (isHovered)
    {
        isHovered = false;
        Refresh();
    }
    event.Skip();
}

void CustomButton::OnMouseClick(wxMouseEvent& event)
{
    if (!this->IsEnabled())
        return;

    if (event.LeftDown())
    {
        if (!isPressed)
        {
            isPressed = true;
            Refresh();

        }
    }
    else if (event.LeftUp())
    {
        if (isPressed)
        {
            isPressed = false;
            Refresh();

            wxCommandEvent clickEvent(wxEVT_BUTTON, GetId());
            wxPostEvent(GetParent(), clickEvent);

            if (is_reenable) {
                this->Disable();
                m_reenableTimer.Start(500, wxTIMER_ONE_SHOT); // Таймер на 2 секунды
            }
        }
    }
    event.Skip();
}

void CustomButton::OnTimer(wxTimerEvent& event)
{
    if (t_alpha < 255 && t_alpha >= 0)
    {
        SetBackgroundColour(wxColour(0, 0, 0, t_alpha));
        Refresh(); // Обновляем панель для отображения изменений

        if (t_alpha < 255) // Для эффекта FadeIn
        {
            t_alpha += 5; // Увеличиваем непрозрачность
        }
        else if (t_alpha > 0) // Для эффекта FadeOut
        {
            t_alpha -= 5; // Уменьшаем непрозрачность
        }
        else
        {
            m_timer.Stop(); // Останавливаем таймер, когда достигли конца
        }
    }

    wxLongLong currentTime = wxGetLocalTimeMillis();
    double elapsed = (currentTime - startTime).ToDouble();
    double progress = elapsed / duration;

    if (progress >= 1.0)
    {
        m_alpha = endAlpha;
        t_alpha = endAlpha == 255 ? 0 : 255;
        m_timer.Stop();
    }
    else
    {
        // Квадратная интерполяция для быстрого начала и медленного окончания
        double lerpProgress = 1 - pow(1 - progress, 2);

        m_alpha = startAlpha + (endAlpha - startAlpha) * lerpProgress;
        t_alpha = endAlpha == 255 ? 255 * (1 - lerpProgress) : 255 * lerpProgress;
    }
}

void CustomButton::StartAnimation()
{
    m_alpha = 0;
    t_alpha = 255;
    startAlpha = 0;
    endAlpha = 255;
    //scrollPos = 200;
    startTime = wxGetLocalTimeMillis();
    duration = 1; // Продолжительность анимации в миллисекундах
    m_timer.Start(2); // Запуск таймера с интервалом 30 мс
}


void CustomButton::CloseAnimation()
{
    m_alpha = 0;
    t_alpha = 0;
    startAlpha = 255;
    endAlpha = 0;
    startTime = wxGetLocalTimeMillis();
    duration = 1; // Продолжительность анимации в миллисекундах
    m_timer.Start(2); // Запуск таймера с интервалом 20 мс
}

void CustomButton::EnableButton()
{
    if (!this->IsEnabled())
    {
        this->Enable();
        Refresh();
    }
}


void CustomButton::OnReenableTimer(wxTimerEvent& event)
{
    this->Enable();
    Refresh(); // Обновляем внешний вид кнопки
}