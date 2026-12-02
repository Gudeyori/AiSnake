#include "Node.h"

// row, col, position, size
Node::Node(int r, int c, Vector2 pos, float s)
{
    row = r;
    col = c;
    position = pos;
    size = s;
}

void Node::DrawPath()
{
    DrawRectangle(position.x, position.y, size, size, fillColor);
}

void Node::Draw()
{
    if (blocked || startEnd)
        DrawRectangle(position.x, position.y, size, size, fillColor);

    DrawRectangleLines(position.x, position.y, size, size, outlineColor);

    if (!startEnd && step != -1)
    {
        text = std::to_string(step);
    }

    int textHeight = 20; // font Size -> text height
    int textWidth = MeasureText(text.c_str(), textHeight); // text width

    DrawText(text.c_str(),
        position.x + size / 2 - textWidth / 2,
        position.y + size / 2 - textHeight / 2,
        textHeight,
        BLACK);
}