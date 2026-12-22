#include "ofApp.h"
#include "ofMain.h"

int main() {
	ofGLWindowSettings settings;
	settings.setSize(1024, 700);
	settings.title = "Film Finder - TMDB API App";
	settings.windowMode = OF_WINDOW;

	auto window = ofCreateWindow(settings);
	ofRunApp(window, make_shared<ofApp>());
	ofRunMainLoop();
}
