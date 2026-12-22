#include "ofApp.h"
#include <cctype>
#include <iomanip>
#include <sstream>

//--------------------------------------------------------------
void ofApp::setup() {
	ofBackground(20, 24, 33);
	ofSetFrameRate(60);

	// Load optional assets from bin/data/ (safe fallback if missing)
	bool loadedTitle = titleFont.load("font.ttf", 20, true, true);
	bool loadedBody = bodyFont.load("font.ttf", 12, true, true);
	hasCustomFont = (loadedTitle && loadedBody);

	hasPlaceholder = placeholderImage.load("no_poster.png");

	searchQuery = "";
	statusMessage = "Enter a film title and press Enter or click SEARCH.";
	isError = false;
	isSearchActive = true;
	hasSearched = false;
	currentIndex = 0;

	// Define UI hitboxes
	searchBox.set(60, 110, 620, 48);
	searchButton.set(695, 110, 130, 48);
	clearButton.set(840, 110, 120, 48);

	prevButton.set(60, 595, 150, 44);
	nextButton.set(810, 595, 150, 44);
}

//--------------------------------------------------------------
void ofApp::update() {
	// Event-driven app; API requests fire on user submit
}

//--------------------------------------------------------------
void ofApp::draw() {
	// Header
	ofSetColor(255);
	if (hasCustomFont) {
		ofSetColor(239, 68, 68);
		titleFont.drawString("FILM FINDER EXPLORER", 60, 58);
		ofSetColor(160, 174, 192);
		bodyFont.drawString("Powered by The Movie Database (TMDB) API v3", 60, 86);
	} else {
		ofDrawBitmapStringHighlight("FILM FINDER EXPLORER", 60, 50, ofColor(220, 38, 38), ofColor(255));
		ofSetColor(160, 174, 192);
		ofDrawBitmapString("Powered by The Movie Database (TMDB) API v3", 60, 82);
	}

	drawSearchBar();
	drawStatusMessage();

	if (!results.empty() && currentIndex >= 0 && currentIndex < static_cast<int>(results.size())) {
		drawFilmCard();
	} else if (hasSearched && isError) {
		ofSetColor(38, 44, 58);
		ofDrawRectRounded(60, 225, 900, 130, 10);
		ofSetColor(248, 113, 113);
		ofDrawBitmapString("Unable to display film results.", 90, 270);
		ofSetColor(200, 210, 220);
		ofDrawBitmapString("Verify your TMDB API key, spelling, or internet connection.", 90, 300);
	}

	// Footer tip
	ofSetColor(120, 130, 145);
	ofDrawBitmapString("Controls: Type title | [ENTER] Search | [LEFT/RIGHT] Browse results | [BACKSPACE] Delete", 60, 672);
}

//--------------------------------------------------------------
void ofApp::drawSearchBar() {
	// Search input box
	ofSetColor(isSearchActive ? ofColor(45, 55, 72) : ofColor(32, 38, 50));
	ofDrawRectRounded(searchBox, 6);
	ofNoFill();
	ofSetColor(isSearchActive ? ofColor(239, 68, 68) : ofColor(90, 100, 115));
	ofDrawRectRounded(searchBox, 6);
	ofFill();

	std::string displayText = searchQuery.empty() ? "Type a film title (e.g., Inception, Interstellar)..." : searchQuery;
	ofSetColor(searchQuery.empty() ? ofColor(130, 140, 155) : ofColor(255));
	ofDrawBitmapString(displayText + (isSearchActive && (ofGetFrameNum() / 30) % 2 == 0 ? "_" : ""),
		searchBox.x + 15, searchBox.y + 30);

	// Search button
	ofSetColor(220, 38, 38);
	ofDrawRectRounded(searchButton, 6);
	ofSetColor(255);
	ofDrawBitmapString("SEARCH", searchButton.x + 38, searchButton.y + 30);

	// Clear button
	ofSetColor(75, 85, 99);
	ofDrawRectRounded(clearButton, 6);
	ofSetColor(255);
	ofDrawBitmapString("CLEAR", clearButton.x + 38, clearButton.y + 30);
}

//--------------------------------------------------------------
void ofApp::drawStatusMessage() {
	ofSetColor(isError ? ofColor(248, 113, 113) : ofColor(110, 231, 183));
	ofDrawBitmapString("Status: " + statusMessage, 60, 192);
}

//--------------------------------------------------------------
void ofApp::drawFilmCard() {
	const FilmData & film = results[currentIndex];

	// Card background
	ofSetColor(32, 38, 50);
	ofDrawRectRounded(60, 225, 900, 350, 12);
	ofNoFill();
	ofSetColor(220, 38, 38, 160);
	ofDrawRectRounded(60, 225, 900, 350, 12);
	ofFill();

	// Left Side: Movie Poster (or fallback placeholder)
	float posterX = 85;
	float posterY = 250;
	float posterW = 200;
	float posterH = 300;

	ofSetColor(255);
	if (hasPoster && posterImage.isAllocated()) {
		posterImage.draw(posterX, posterY, posterW, posterH);
	} else if (hasPlaceholder && placeholderImage.isAllocated()) {
		placeholderImage.draw(posterX, posterY, posterW, posterH);
	} else {
		ofSetColor(45, 55, 72);
		ofDrawRectRounded(posterX, posterY, posterW, posterH, 6);
		ofSetColor(150, 160, 175);
		ofDrawBitmapString("NO POSTER\nAVAILABLE", posterX + 60, posterY + 145);
	}

	// Right Side: Film Details
	float textX = 315;

	ofSetColor(255);
	if (hasCustomFont) {
		titleFont.drawString(film.title, textX, 275);
	} else {
		ofDrawBitmapStringHighlight(film.title, textX, 265, ofColor(220, 38, 38), ofColor(255));
	}

	std::string counter = "Result " + ofToString(currentIndex + 1) + " of " + ofToString(results.size());
	ofSetColor(180, 192, 208);
	ofDrawBitmapString(counter, 795, 265);

	// Divider
	ofSetColor(68, 78, 94);
	ofDrawLine(textX, 290, 935, 290);

	// Metadata Row
	ofSetColor(252, 165, 165);
	ofDrawBitmapString("RELEASE DATE", textX, 322);
	ofSetColor(255);
	ofDrawBitmapString(film.releaseDate, textX, 344);

	ofSetColor(252, 165, 165);
	ofDrawBitmapString("USER RATING", textX + 200, 322);
	ofSetColor(255);
	ofDrawBitmapString(ofToString(film.rating, 1) + " / 10 (" + ofToString(film.voteCount) + ")", textX + 200, 344);

	ofSetColor(252, 165, 165);
	ofDrawBitmapString("LANGUAGE", textX + 460, 322);
	ofSetColor(255);
	ofDrawBitmapString(ofToUpper(film.language), textX + 460, 344);

	// Plot Summary
	ofSetColor(252, 165, 165);
	ofDrawBitmapString("PLOT SUMMARY", textX, 388);
	ofSetColor(230, 236, 245);
	ofDrawBitmapString(wrapText(film.overview, 74), textX, 412);

	// Navigation buttons for multiple search results
	if (results.size() > 1) {
		ofSetColor(currentIndex > 0 ? ofColor(55, 65, 81) : ofColor(35, 40, 50));
		ofDrawRectRounded(prevButton, 6);
		ofSetColor(currentIndex > 0 ? ofColor(255) : ofColor(110, 115, 125));
		ofDrawBitmapString("< PREVIOUS", prevButton.x + 32, prevButton.y + 27);

		bool hasNext = currentIndex < static_cast<int>(results.size()) - 1;
		ofSetColor(hasNext ? ofColor(55, 65, 81) : ofColor(35, 40, 50));
		ofDrawRectRounded(nextButton, 6);
		ofSetColor(hasNext ? ofColor(255) : ofColor(110, 115, 125));
		ofDrawBitmapString("NEXT >", nextButton.x + 48, nextButton.y + 27);
	}
}

//--------------------------------------------------------------
void ofApp::loadCurrentPoster() {
	hasPoster = false;
	posterImage.clear();

	if (results.empty() || currentIndex < 0 || currentIndex >= static_cast<int>(results.size())) {
		return;
	}

	const std::string & path = results[currentIndex].posterPath;
	if (path.empty()) return;

	std::string imageUrl = "https://image.tmdb.org/t/p/w342" + path;
	ofHttpResponse imgResp = ofLoadURL(imageUrl);
	if (imgResp.status == 200) {
		hasPoster = posterImage.load(imgResp.data);
	}
}

//--------------------------------------------------------------
void ofApp::fetchFilms(const std::string & query) {
	std::string trimmed = ofTrim(query);
	if (trimmed.empty()) {
		statusMessage = "Input cannot be empty. Please type a film title.";
		isError = true;
		results.clear();
		hasPoster = false;
		hasSearched = true;
		return;
	}

	if (apiKey == "YOUR_TMDB_API_KEY" || apiKey.empty()) {
		statusMessage = "Missing TMDB API key. Paste your v3 key into ofApp.h.";
		isError = true;
		results.clear();
		hasPoster = false;
		hasSearched = true;
		return;
	}

	hasSearched = true;
	results.clear();
	currentIndex = 0;
	hasPoster = false;

	std::string url = "https://api.themoviedb.org/3/search/movie?api_key=" + apiKey + "&query=" + urlEncode(trimmed);

	ofHttpResponse response = ofLoadURL(url);

	if (response.status != 200) {
		if (response.status == 401) {
			statusMessage = "HTTP 401: Invalid TMDB API key. Check your key in ofApp.h.";
		} else {
			statusMessage = "API error (HTTP " + ofToString(response.status) + "). Check internet connection.";
		}
		isError = true;
		return;
	}

	try {
		ofJson jsonData = ofJson::parse(response.data.getText());
		if (!jsonData.contains("results") || !jsonData["results"].is_array() || jsonData["results"].empty()) {
			statusMessage = "No films found matching '" + trimmed + "'.";
			isError = true;
			return;
		}

		for (const auto & item : jsonData["results"]) {
			FilmData film;
			film.id = item.value("id", 0);
			film.title = item.value("title", "Untitled");
			film.releaseDate = item.value("release_date", "Unknown");
			if (film.releaseDate.empty()) film.releaseDate = "Unknown";

			film.overview = item.value("overview", "No plot summary available.");
			if (film.overview.empty()) film.overview = "No plot summary available.";

			if (item.contains("poster_path") && item["poster_path"].is_string()) {
				film.posterPath = item["poster_path"].get<std::string>();
			}

			film.rating = item.value("vote_average", 0.0);
			film.voteCount = item.value("vote_count", 0);
			film.language = item.value("original_language", "N/A");

			results.push_back(film);
		}

		loadCurrentPoster();
		isError = false;
		statusMessage = "Found " + ofToString(results.size()) + " film(s) for '" + trimmed + "'.";
	} catch (const std::exception & e) {
		statusMessage = std::string("JSON parsing error: ") + e.what();
		isError = true;
		results.clear();
	}
}

//--------------------------------------------------------------
std::string ofApp::urlEncode(const std::string & value) const {
	std::ostringstream escaped;
	escaped.fill('0');
	escaped << std::hex;

	for (unsigned char c : value) {
		if (std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
			escaped << c;
		} else if (c == ' ') {
			escaped << "%20";
		} else {
			escaped << '%' << std::setw(2) << int(c);
		}
	}
	return escaped.str();
}

//--------------------------------------------------------------
std::string ofApp::wrapText(const std::string & text, size_t maxLineLength) const {
	std::istringstream words(text);
	std::string word, result, line;

	while (words >> word) {
		if (line.length() + word.length() + 1 > maxLineLength) {
			result += line + "\n";
			line = word;
		} else {
			if (!line.empty()) line += " ";
			line += word;
		}
	}
	result += line;
	return result;
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key) {
	if (key == OF_KEY_RIGHT && !results.empty()) {
		if (currentIndex < static_cast<int>(results.size()) - 1) {
			currentIndex++;
			loadCurrentPoster();
		}
		return;
	} else if (key == OF_KEY_LEFT && !results.empty()) {
		if (currentIndex > 0) {
			currentIndex--;
			loadCurrentPoster();
		}
		return;
	}

	if (!isSearchActive) return;

	if (key == OF_KEY_RETURN) {
		fetchFilms(searchQuery);
	} else if (key == OF_KEY_BACKSPACE || key == OF_KEY_DEL) {
		if (!searchQuery.empty()) searchQuery.pop_back();
	} else if (key >= 32 && key <= 126 && searchQuery.size() < 50) {
		searchQuery += static_cast<char>(key);
	}
}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button) {
	if (searchBox.inside(x, y)) {
		isSearchActive = true;
	} else if (searchButton.inside(x, y)) {
		fetchFilms(searchQuery);
	} else if (clearButton.inside(x, y)) {
		searchQuery = "";
		results.clear();
		currentIndex = 0;
		hasPoster = false;
		hasSearched = false;
		isError = false;
		statusMessage = "Cleared. Enter a new film title.";
	} else if (prevButton.inside(x, y) && currentIndex > 0) {
		currentIndex--;
		loadCurrentPoster();
	} else if (nextButton.inside(x, y) && currentIndex < static_cast<int>(results.size()) - 1) {
		currentIndex++;
		loadCurrentPoster();
	} else {
		isSearchActive = false;
	}
}
