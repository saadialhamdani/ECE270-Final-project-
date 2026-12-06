#include "ofApp.h"

void ofApp::clearDistance(int d[][21]) {
	for (int r = 0; r < 21; r++) {
		for (int c = 0; c < 21; c++) {
			d[r][c] = -1;
		}
	}
}

// Breadth-first search using two plain arrays as a queue.
void ofApp::calculateDistance(int d[][21], int row, int col) {
	int qr[441], qc[441];
	int head = 0, tail = 0;

	clearDistance(d);
	if (!openTile(row, col))
		return;

	d[row][col] = 0;
	qr[tail] = row;
	qc[tail] = col;
	tail++;

	while (head < tail) {
		int r = qr[head];
		int c = qc[head];
		head++;

		for (int k = 0; k < 4; k++) {
			int nr = r + dr[k];
			int nc = c + dc[k];

			if (openTile(nr, nc) && d[nr][nc] == -1) {
				d[nr][nc] = d[r][c] + 1;
				qr[tail] = nr;
				qc[tail] = nc;
				tail++;
			}
		}
	}
}

// Select the neighbor that is closest to the target.
int ofApp::findDirection(int d[][21], int row, int col) {
	if (!openTile(row, col) || d[row][col] <= 0)
		return -1;

	int bestDirection = -1;
	int bestDistance = d[row][col];

	for (int k = 0; k < 4; k++) {
		int nr = row + dr[k];
		int nc = col + dc[k];

		if (openTile(nr, nc) && d[nr][nc] >= 0) {
			if (d[nr][nc] < bestDistance) {
				bestDistance = d[nr][nc];
				bestDirection = k;
			}
		}
	}
	return bestDirection;
}

void ofApp::moveGhosts(Ghost g[], int n) {
	// Save positions even if the ghosts are frozen.
	for (int i = 0; i < n; i++) {
		g[i].oldRow = g[i].row;
		g[i].oldCol = g[i].col;
	}

	if (freezeFrames > 0 || gameOver || gameWon)
		return;

	if (powerFrames == 0) {
		calculateDistance(redDistance, playerRow, playerCol);

		int targetRow = playerRow + 2 * dr[dir];
		int targetCol = playerCol + 2 * dc[dir];

		if (!openTile(targetRow, targetCol)) {
			targetRow = playerRow;
			targetCol = playerCol;
		}
		calculateDistance(pinkDistance, targetRow, targetCol);
	}

	for (int i = 0; i < n; i++) {
		int r = g[i].row;
		int c = g[i].col;
		int chosen = -1;

		// Red: shortest path to the player.
		if (powerFrames == 0 && g[i].type == 0) {
			chosen = findDirection(redDistance, r, c);
		}
		// Pink: shortest path to a tile two steps ahead.
		else if (powerFrames == 0 && g[i].type == 1) {
			if (pinkDistance[r][c] == -1)
				chosen = findDirection(redDistance, r, c);
			else
				chosen = findDirection(pinkDistance, r, c);
		}
		// Blue and orange, or any ghost during power mode.
		else {
			int options[4];
			int count = 0;
			int reverse = (g[i].direction + 2) % 4;

			for (int k = 0; k < 4; k++) {
				if (!openTile(r + dr[k], c + dc[k]))
					continue;

				// Orange avoids reversing unless it has no other choice.
				if (powerFrames == 0 && g[i].type == 3 && k == reverse)
					continue;

				options[count] = k;
				count++;
			}

			if (count > 0) {
				chosen = options[myRandom(count)];
			} else if (powerFrames == 0 && g[i].type == 3) {
				if (openTile(r + dr[reverse], c + dc[reverse]))
					chosen = reverse;
			}
		}

		if (chosen >= 0 && chosen < 4) {
			int nr = r + dr[chosen];
			int nc = c + dc[chosen];

			if (openTile(nr, nc)) {
				g[i].row = nr;
				g[i].col = nc;
				g[i].direction = chosen;
			}
		}
	}
}

bool ofApp::checkCollision(Ghost g) {
	// Player and ghost are on the same tile.
	if (playerRow == g.row && playerCol == g.col)
		return true;

	// Player and ghost exchanged tiles in the same update.
	if (playerRow == g.oldRow && playerCol == g.oldCol && oldPlayerRow == g.row && oldPlayerCol == g.col)
		return true;

	return false;
}
