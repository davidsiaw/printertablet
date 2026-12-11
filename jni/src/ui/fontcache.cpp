#include "fontcache.hpp"

#include "printlog.hpp"
#include "scripting.hpp"

FontCache::FontCache()
{
}

FontCache::~FontCache()
{
    // Before `data`, which they read from.
    for (std::map<int, TTF_Font*>::iterator it = fonts.begin(); it != fonts.end(); ++it)
    {
        if (it->second) TTF_CloseFont(it->second);
    }
}

bool FontCache::Load(const std::string& path)
{
    Uint32 started = SDL_GetTicks();
    if (!Scripting::ReadFile(path, data) || data.empty())
    {
        printlog("FontCache: cannot read %s: %s\n", path.c_str(), SDL_GetError());
        data.clear();
        return false;
    }
    printlog("FontCache: read %s (%u KB) in %u ms\n", path.c_str(), (unsigned)(data.size() / 1024),
             SDL_GetTicks() - started);
    return true;
}

TTF_Font* FontCache::Get(int size)
{
    std::map<int, TTF_Font*>::iterator it = fonts.find(size);
    if (it != fonts.end()) return it->second;

    TTF_Font* font = nullptr;
    if (!data.empty())
    {
        // freesrc = 1 frees the RWops when the font closes, not `data`.
        Uint32 started = SDL_GetTicks();
        font = TTF_OpenFontRW(SDL_RWFromConstMem(data.data(), (int)data.size()), 1, size);
        if (!font) printlog("FontCache: cannot open size %d: %s\n", size, TTF_GetError());
        // Opened after startup means something wasn't preloaded (or text was
        // shrunk to fit): visible here.
        else printlog("FontCache: opened size %d in %u ms\n", size, SDL_GetTicks() - started);
    }
    fonts[size] = font;   // a failure is remembered too, so it isn't retried every frame
    return font;
}
