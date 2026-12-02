#pragma once
#include "raylib.h"
#include <string>

struct Node
{
    int row, col;
    Vector2 position;
    float size; // NODE_SIZE x NODE_SIZE
    Color outlineColor = GRAY;
    Color fillColor = DARKGRAY; // default for all blocked nodes
    bool blocked = false;
    bool startEnd = false;
    Node* parent = nullptr; // the node that led to this node in the path finding
    int step = -1;

    bool visited = false; // whether we have visited this node in this current path finding or not

    std::string text = "";

    // row, col, position, size
    Node(int r, int c, Vector2 pos, float s);

    void DrawPath();

    void Draw();
};