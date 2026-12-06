#include "ofApp.h"

void ofApp::makeMap() {
	const int layout[21][21] = {
		{ 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
		{ 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1 },
		{ 1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 2, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1 },
		{ 1, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 1 },
		{ 1, 2, 1, 1, 1, 2, 1, 1, 1, 2, 2, 2, 1, 1, 1, 2, 1, 1, 1, 2, 1 },
		{ 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1 },
		{ 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1 },
		{ 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1 },
		{ 1, 2, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 2, 1 },
		{ 1, 2, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 2, 1 },
		{ 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1 },
		{ 1, 2, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 2, 1 },
		{ 1, 2, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 2, 1 },
		{ 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1 },
		{ 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1 },
		{ 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1 },
		{ 1, 2, 1, 1, 1, 2, 1, 1, 1, 2, 2, 2, 1, 1, 1, 2, 1, 1, 1, 2, 1 },
		{ 1, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 1 },
		{ 1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 2, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1 },
		{ 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1 },
		{ 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 }
	};

	pelletsRemaining = 0;

	for (int r = 0; r < 21; r++) {
		for (int c = 0; c < 21; c++) {

			maze[r][c] = layout[r][c];

			if (maze[r][c] == 2 || maze[r][c] == 3) {
				pelletsRemaining++;
			}
		}
	}
}

void ofApp::drawMap() {

	ofFill();
	ofSetColor(0);
	ofDrawRectangle(x0, y0, 21 * tileSize, 21 * tileSize);

	for (int r = 0; r < 21; r++) {
		for (int c = 0; c < 21; c++) {

			float x = x0 + c * tileSize;
			float y = y0 + r * tileSize;

			float centerX = x + tileSize / 2.0f;
			float centerY = y + tileSize / 2.0f;

			// Wall
			if (maze[r][c] == 1) {
				ofSetColor(0, 0, 255);
				ofDrawRectangle(x, y, tileSize, tileSize);
			}

			// Regular pellet
			else if (maze[r][c] == 2) {
				ofSetColor(255);
				ofDrawCircle(centerX, centerY, 3);
			}

			// Power pellet
			else if (maze[r][c] == 3) {
				ofSetColor(255);
				ofDrawCircle(centerX, centerY, 6);
			}
		}
	}
}

bool ofApp::openTile(int row, int col) {

	if (row < 0 || row >= 21)
		return false;

	if (col < 0 || col >= 21)
		return false;

	if (maze[row][col] == 1)
		return false;

	return true;
}
