#include "Rectangle.h"



Rectangle::Rectangle(int width, int height) : Geometry(width, height) {}



void Rectangle::Draw(SDL_Renderer* renderer)
{
    Vector2<float> pos = GetPosition(0.0f, 0.0f);

    SDL_FRect rect;
    rect.x = pos._x;
    rect.y = pos._y;
    rect.w = static_cast<float>(m_width);
    rect.h = static_cast<float>(m_height);

    SDL_RenderRect(renderer, &rect);
}

int Rectangle::GetWidth() const
{
    return m_width;
}

int Rectangle::GetHeight() const
{
    return m_height;
}

bool Rectangle::IsColliding(const Rectangle* target) const
{
    Vector2<float> aPos = GetPosition(0.0f, 0.0f);
    Vector2<float> bPos = target->GetPosition(0.0f, 0.0f);

    return !(
        aPos._x + m_width  < bPos._x ||
        aPos._x > bPos._x + target->m_width ||
        aPos._y + m_height < bPos._y ||
        aPos._y > bPos._y + target->m_height
        );
}