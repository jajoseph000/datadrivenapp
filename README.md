# Film Finder Explorer

A C++ desktop application built with **openFrameworks** and **Visual Studio Community** for the **Bath Spa University CodeLab II – Data Driven App** assessment. It connects to **The Movie Database (TMDB) API v3** to fetch live film data over HTTP, parse JSON responses, and display results in a dark-themed interactive GUI.

---

## Features

- **Live Film Search:** Search for films by title using the **SEARCH** button or pressing **Enter**.
- **Rich Result Cards:** Displays the film's poster image, title, release date, rating, language code, and a word-wrapped plot summary.
- **Multi-Result Pagination:** Browse up to 20 search results using the **PREV** / **NEXT** buttons or the Left/Right arrow keys.
- **URL Encoding:** Automatically encodes spaces (`%20`) and special characters via a custom `urlEncode()` helper to safely handle multi-word queries.
- **Text Wrapping:** Uses a custom `wrapText()` function (74-character line limit) so long plot summaries stay neatly inside the result card.
- **Clear & Error Handling:** Includes a **CLEAR** button to reset the UI state, empty-input validation, HTTP 401/network error messages, and safe fallbacks if optional assets (`font.ttf` / `no_poster.png`) or poster images are missing.

---

## Tech Stack

- **Language:** C++
- **Framework:** [openFrameworks](https://openframeworks.cc/documentation/) (`ofLoadURL`, `ofJson`, `ofTrueTypeFont`, `ofImage`)
- **API:** [TMDB API v3](https://developer.themoviedb.org/reference/intro/getting-started)
- **IDE:** Visual Studio Community

---

## Project Structure

```text
├── bin/
│   └── data/               # Optional assets (font.ttf, no_poster.png)
├── src/
│   ├── main.cpp            # Window setup (1024x700) & app entry point
│   ├── ofApp.h             # FilmData struct & ofApp class declarations
│   └── ofApp.cpp           # GUI rendering, HTTP/JSON logic, event handling
├── addons.make             # openFrameworks addons configuration
├── config.make             # Build configuration
├── datadrivenapp.sln       # Visual Studio solution file
├── datadrivenapp.vcxproj   # Visual Studio project file
└── README.md               # Project documentation
