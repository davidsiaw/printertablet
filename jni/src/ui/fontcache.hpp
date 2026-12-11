#ifndef FONTCACHE_HPP
#define FONTCACHE_HPP

#include <map>
#include <string>

#include <SDL_ttf.h>

// The UI's font, one TTF_Font per point size, all opened from a copy of the
// file in memory.
//
// Why in memory: on Android the font is a compressed asset inside the APK,
// and SDL can't seek in those: it re-reads from the start to go backwards.
// FreeType jumps around the file to open a size and to load each glyph, so
// opening it from the APK took seconds per size on the tablet. Reading the
// whole file once, sequentially, avoids that.
//
// Owned by the app (not the renderer), so it survives the GL context being
// replaced. Main thread only.
class FontCache
{
public:
    FontCache();
    ~FontCache();

    // Reads the font file into memory. False (and logged) if it can't.
    bool Load(const std::string& path);

    // The font at `size` points, opened on first use; nullptr if unavailable.
    TTF_Font* Get(int size);

    // Opens `size` now, so drawing doesn't have to later.
    void Preload(int size) { Get(size); }

private:
    std::string data;                   // the whole font file
    std::map<int, TTF_Font*> fonts;     // by point size; they read from `data`

    FontCache(const FontCache&);
    FontCache& operator=(const FontCache&);
};

#endif // FONTCACHE_HPP
