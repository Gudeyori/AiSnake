#pragma once
#include <vector>
#include "Node.h"

/*
	Print the step on each node -> done
	Then expand to DFS
	Animate the tracd path
*/

class AiSnake
{
public:

#define ROWS 20 // 17
#define COLS 40 // 26
#define NODE_SIZE 40

	std::vector<std::vector<Node>> grid; // 2D vector of Nodes

	void Main(); // the Raylib stuff
	void Start(); // where starting stuff goes
	void Update(); // frame by frame calculation

	void ResetNodes()
	{
		// reset each node to visited = false
		for (int row = 0; row < ROWS; row++)
		{
			for (int col = 0; col < COLS; col++)
			{
				grid[row][col].visited = false;
			}
		}
	}

	std::vector<Node*> GetNeighbors(Node* node);

	Node* start;
	Node* end;

	void BFS(Node* start, Node* end);
	void DFS(Node* start, Node* end);
	std::vector<Node*> currentPath;
	std::vector<Node*> bfsTracedPath; // the path that BFS found
	std::vector<Node*> dfsTracedPath; // the path that DFS found
	Color pathingColor = WHITE;
	Color BfsColor = PINK;
	Color DfsColor = YELLOW;
};