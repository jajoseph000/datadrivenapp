#pragma once
#include "ofMain.h"
#include <vector>

// OOP data model representing a single film returned by TMDB
struct FilmData {
	int id = 0;
	std::string title = "";
	std::string releaseDate = "N/A";
	std::string overview = "No plot summary available.";
	std::string posterPath = "";
	double rating = 0.0;
	int voteCount = 0;
	std::string language = "N/A";
};

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void update() override;
	void draw() override;

	void keyPressed(int key) override;
	void mousePressed(int x, int y, int button) override;

private:
	// Helper methods
	void fetchFilms(const std::string & query);
	void loadCurrentPoster();
	std::string urlEncode(const std::string & value) const;
	std::string wrapText(const std::string & text, size_t maxLineLength) const;
	void drawSearchBar();
	void drawFilmCard();
	void drawStatusMessage();

	// API key (replace with your TMDB v3 API key)
	std::string apiKey = "f64e2ca5ee7d796c074084b210295ed4";

	// Assets (optional files stored in bin/data/)
	ofTrueTypeFont titleFont;
	ofTrueTypeFont bodyFont;
	bool hasCustomFont = false;

	ofImage posterImage;
	ofImage placeholderImage;
	bool hasPlaceholder = false;
	bool hasPoster = false;

	// Application state
	std::string searchQuery;
	std::string statusMessage;
	bool isError;
	bool isSearchActive;
	bool hasSearched;

	// Multiple search results storage
	std::vector<FilmData> results;
	int currentIndex;

	// UI rectangles
	ofRectangle searchBox;
	ofRectangle searchButton;
	ofRectangle clearButton;
	ofRectangle prevButton;
	ofRectangle nextButton;
};
