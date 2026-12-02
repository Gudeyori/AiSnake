
#pragma once
#include "raylib.h"
#include <string>

struct Node
{
    int row, col;
    Vector2 position;
    float size; // NODE_SIZE x NODE_SIZE

    Color outlineColor = GRAY;
    Color fillColor = DARKGRAY;

    bool blocked = false;
    bool startEnd = false;

    Node* parent = nullptr;
    int step = -1;

    bool visited = false;

    std::string text = "";

    Node(int r, int c, Vector2 pos, float s);

    void DrawPath();
    void Draw();
};