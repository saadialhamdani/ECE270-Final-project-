#include "ofApp.h"

int ofApp::myClamp(int x, int low, int high) {
	if (x < low)
		return low;

	if (x > high)
		return high;

	return x;
}

float ofApp::myMap(float x, float a, float b,
	float c, float d) {
	return c + (x - a) * (d - c) / (b - a);
}

void ofApp::fillSequence(int a[], int n) {
	for (int i = 0; i < n; i++) {
		a[i] = 50 * (i + 1);
	}
}

int ofApp::myRandom(int limit) {
	seed = (25173u * seed + 13849u) % 65536u;

	return (seed / 256u) % limit;
}
