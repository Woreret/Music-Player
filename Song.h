#pragma once
#include <string>
#include <iostream>

struct Song {
    std::string title;
    std::string artist;
    int duration;

    Song() : title("Unknown"), artist("Unknown"), duration(0) {}
    Song(std::string t, std::string a, int d) : title(std::move(t)), artist(std::move(a)), duration(d) {}
    bool operator==(const Song& other) const {
        return title == other.title && artist == other.artist && duration == other.duration;
    }
    friend std::ostream& operator<<(std::ostream& os, const Song& song) {
        int m = song.duration / 60;
        int s = song.duration % 60;
        os << "\"" << song.title << "\" - " << song.artist 
           << " [" << m << ":" << (s < 10 ? "0" : "") << s << "]";
        return os;
    }
};
