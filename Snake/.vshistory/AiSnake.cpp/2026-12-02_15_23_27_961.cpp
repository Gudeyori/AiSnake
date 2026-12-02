#include "AiSnake.h"
#include "raylib.h"
#include <time.h>
#include <queue>
#include <stack>
#include <algorithm>
#include <iostream>

void AiSnake::Main()
{
	Start();

	int width = COLS * NODE_SIZE;
	int height = ROWS * NODE_SIZE;

	InitWindow(width, height, "Ai Snake Game");
	SetTargetFPS(60);

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(RAYWHITE);
		Update();
		EndDrawing();
	}

	CloseWindow();
}

Node* findAnUnblockedNode(std::vector<std::vector<Node>>& grid)
{
	SetRandomSeed(time(0));
	int ranRow, randCol; // 3, 8

	do
	{
		ranRow = GetRandomValue(0, grid.size() - 1);
		randCol = GetRandomValue(0, grid[0].size() - 1);
	} while (grid[ranRow][randCol].blocked || grid[ranRow][randCol].startEnd);

	return &grid[ranRow][randCol];
}

void AiSnake::Start()
{
	// clear grid! :D
	grid.clear();

	// populate the grid
	for (int row = 0; row < ROWS; row++)
	{
		std::vector<Node> rowNodes;
		float y = NODE_SIZE * row;
		for (int col = 0; col < COLS; col++)
		{
			float x = NODE_SIZE * col;
			Node node = Node(row, col, { x, y }, NODE_SIZE);
			rowNodes.push_back(node);
		}
		grid.push_back(rowNodes);
	}


	int blockedPercentage = grid.size() * grid[0].size() * 0.3; // 30% grid blocked

	for (int i = 0; i < blockedPercentage; i++)
		findAnUnblockedNode(grid)->blocked = true;



	start = findAnUnblockedNode(grid);
	start->fillColor = BLUE;
	start->startEnd = true;
	start->text = "S";

	end = findAnUnblockedNode(grid);
	end->fillColor = GREEN;
	end->startEnd = true;
	end->text = "E";
}

void AiSnake::Update()
{

	if (IsKeyPressed(KEY_B)) // pink line
	{
		ResetNodes();
		bfsTracedPath.clear();

		BFS(start, end);
		currentPath = bfsTracedPath;
		pathingColor = BfsColor;

		animatedPathIndex = 0;
		frameCounter = 0;
	}

	if (IsKeyPressed(KEY_D)) // yellow line 
	{
		ResetNodes();
		dfsTracedPath.clear();

		DFS(start, end);
		currentPath = dfsTracedPath;
		pathingColor = DfsColor;

		animatedPathIndex = 0;
		frameCounter = 0;
	}

	if (IsKeyPressed(KEY_R))
	{
		GenerateNewGrid();
	}

	AnimatePath(currentPath);

	// go through the entire grid and draw each node
	for (int i = 0; i < grid.size(); i++)
		for (int j = 0; j < grid[i].size(); j++)
			grid[i][j].Draw();

}

void AiSnake::GenerateNewGrid()
{
	// clear the existing grid
	grid.clear();

	// clear previous paths
	bfsTracedPath.clear();
	dfsTracedPath.clear();
	currentPath.clear();

	// reset animation
	animatedPathIndex = 0;
	frameCounter = 0;

	// generate a fresh grid with new obstacles and endpoints
	Start();
}

void AiSnake::ResetNodes()
{
	// reset each node to visited = false
	for (int row = 0; row < ROWS; row++)
	{
		for (int col = 0; col < COLS; col++)
		{
			grid[row][col].visited = false;
			grid[row][col].step = -1;
			grid[row][col].parent = nullptr;

			if (!grid[row][col].startEnd)
			{
				grid[row][col].text = "";
			}
		}
	}
}

void AiSnake::AnimatePath(std::vector<Node*>& currentPath)
{
	if (currentPath.empty())
		return;

	frameCounter++;

	if (frameCounter >= framesPerNode)
	{
		frameCounter = 0;
		animatedPathIndex++;

		// restart animation when the end is reached
		if (animatedPathIndex >= currentPath.size())
		{
			animatedPathIndex = 0;
		}
	}

	for (int i = 0; i < animatedPathIndex; i++)
	{
		currentPath[i]->fillColor = pathingColor;
		currentPath[i]->DrawPath();
	}
}

void AiSnake::BFS(Node* start, Node* end)
{
	std::queue<Node*> openSet;
	openSet.push(start);
	start->visited = true;

	while (!openSet.empty())
	{
		Node* current = openSet.front();
		openSet.pop();

		if (current->row == end->row && current->col == end->col)
		{
			while (current != start)
			{
				bfsTracedPath.push_back(current);
				current = current->parent;
			}

			std::reverse(bfsTracedPath.begin(), bfsTracedPath.end());

			return;
		}

		for (Node* neighbor : GetNeighbors(current))
		{
			if (neighbor->visited || neighbor->blocked)
				continue;
			neighbor->visited = true;
			neighbor->parent = current;
			openSet.push(neighbor);
			neighbor->step = current->step + 1;
		}
	}

	std::cout << "No path found from start to end." << std::endl;
}

void AiSnake::DFS(Node* start, Node* end)
{
	std::stack<Node*> openSet;
	openSet.push(start);
	start->visited = true;

	while (!openSet.empty())
	{
		Node* current = openSet.top();
		openSet.pop();

		if (current->row == end->row && current->col == end->col)
		{
			while (current != start)
			{
				dfsTracedPath.push_back(current);
				current = current->parent;
			}

			std::reverse(dfsTracedPath.begin(), dfsTracedPath.end());

			return;
		}

		for (Node* neighbor : GetNeighbors(current))
		{
			if (neighbor->visited || neighbor->blocked)
				continue;
			neighbor->visited = true;
			neighbor->parent = current;
			openSet.push(neighbor);
			neighbor->step = current->step + 1;
		}
	}
	std::cout << "No path found from start to end." << std::endl;
}

std::vector<Node*> AiSnake::GetNeighbors(Node* node)
{
	std::vector<Node*> neightbors;

	auto isWithinGrid = [&](int row, int col) -> bool
		{
			return row >= 0 &&
				col >= 0 &&
				row < ROWS &&
				col < COLS;
		};

	if (isWithinGrid(node->row - 1, node->col))
		neightbors.push_back(&grid[node->row - 1][node->col]);

	if (isWithinGrid(node->row + 1, node->col))
		neightbors.push_back(&grid[node->row + 1][node->col]);

	if (isWithinGrid(node->row, node->col - 1))
		neightbors.push_back(&grid[node->row][node->col - 1]);

	if (isWithinGrid(node->row, node->col + 1))
		neightbors.push_back(&grid[node->row][node->col + 1]);

	return neightbors;
}