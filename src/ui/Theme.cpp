#include "ui/Theme.h"

#include "core/LiveColors.h"

#include <juce_core/juce_core.h>

namespace sonora::ui
{

namespace
{
SkColor rgb(uint32_t v)
{
    return SkColorSetRGB((v >> 16) & 0xff, (v >> 8) & 0xff, v & 0xff);
}

SkColor rgba(uint32_t v)
{
    return SkColorSetARGB(v & 0xff, (v >> 24) & 0xff, (v >> 16) & 0xff, (v >> 8) & 0xff);
}

// Parses "#rrggbb" or "#rrggbbaa".
bool parseHex(const juce::String& s, SkColor& out)
{
    if (! s.startsWithChar('#'))
        return false;
    const auto hex = s.substring(1);
    const auto v = (uint32_t) hex.getHexValue64();
    if (hex.length() == 6)
        out = rgb(v);
    else if (hex.length() == 8)
        out = rgba(v);
    else
        return false;
    return true;
}
} // namespace

Theme::Theme()
{
    // Approximation of Live 12's light, cool, high-contrast look, measured from screenshots of a
    // running Live. Import a real .ask (Options > Load Live Theme) for exact values or another theme.
    const std::pair<const char*, uint32_t> defaults[] = {
        {"Desktop", 0x737782},
        {"SurfaceArea", 0x575b67},
        {"SurfaceBackground", 0xa4a8b1},
        {"SurfaceHighlight", 0xc0c3cb},
        {"DetailViewBackground", 0xcbced4},
        {"ControlBackground", 0xd4d6dc},
        {"ControlForeground", 0x020308},
        {"ControlDisabled", 0xf3f4f5},
        {"ControlFillHandle", 0xd4d6dc},
        {"ControlOnForeground", 0x020308},
        {"ControlOffForeground", 0x020308},
        {"ControlContrastFrame", 0x313541},
        {"ControlSelectionFrame", 0x313541},
        {"ControlTextBack", 0xe4e5e9},
        {"TextDisabled", 0x575b67},
        {"ChosenDefault", 0xffb901},
        {"FreezeColor", 0x4391e6},
        {"ChosenAlternative", 0x00eeff},
        {"ChosenRecord", 0xff595f},
        {"ChosenPlay", 0x00faa3},
        {"ChosenAlert", 0xff7d43},
        {"ChosenPreListen", 0x1a7df1},
        {"RangeDefault", 0x00eeff},
        {"ViewControlOn", 0xffb901},
        {"ViewControlOff", 0xa4a8b1},
        {"ClipSlotButton", 0x3f434f},
        {"ClipText", 0x000000},
        {"ClipBorder", 0x000000},
        {"SceneContrast", 0x494d59},
        {"SelectionBackground", 0xcdf8ff},
        {"SelectionForeground", 0x020308},
        {"StandbySelectionBackground", 0xabc6cb},
        {"SelectionFrame", 0x1e222d},
        {"BrowserBar", 0xa4a8b1},
        {"TreeRowCategoryForeground", 0x313541},
        {"TreeColumnHeadBackground", 0xc0c3cb},
        {"TreeColumnHeadForeground", 0x1e222d},
        {"TreeColumnHeadControl", 0x575b67},
        {"DisplayBackground", 0x3f434f},
        {"MeterBackground", 0x090c16},
        {"LoopColor", 0x1e222d},
        {"ArrangementRulerMarkings", 0x1e222d},
        {"GridLabel", 0x1e222d},
        {"WaveformColor", 0x070b14},
        {"AutomationColor", 0xea3c3c},
        {"AutomationDisabled", 0x595959}, // UI-75: overridden automation (the reference's Default Light Cool High)
        {"AutomationWrite", 0xff8a1f},    // UI-77: Automation Write mode tint (the reference uses orange for its other map mode)
        {"Poti", 0x090c16},
        {"PotiNeedle", 0x090c16},
        {"DeactivatedPoti", 0x575b67},
        {"TransportOffBackground", 0xa4a8b1},
        {"TransportOffForeground", 0x020308},
        {"TransportSelectionBackground", 0xd4d6dc},
        {"MainViewFocusIndicator", 0x1e222d},
        {"ScrollbarInnerHandle", 0x3f434f},
        {"SpectrumDefaultColor", 0xbfc2cb},
        {"RetroDisplayBackground", 0x090c16},
        {"RetroDisplayForeground", 0xffb901},
        {"RetroDisplayForeground2", 0x00eeff},
        {"RetroDisplayScaleText", 0xd5d7dd},
        {"SampleDisplayBackground", 0x2e6c79}, // the sampler's sample view (measured)
        {"PianoBlackKey", 0x3d414d},
        {"PianoWhiteKey", 0xf3f4f5},
        {"PianoKeySeparator", 0xa4a8b1},
        {"Modulation", 0x008cad},
        {"RangeEditField", 0x00cadb},
        {"MacroAssignment", 0x5cc83a}, // UI-66: rack Map mode (an approximation; a loaded .ask theme overrides it)
        {"Operator1", 0xe0d825}, // DEV-28a: Operator's oscillator colours A..D (the reference's light and dark themes agree)
        {"Operator2", 0x29d6cd},
        {"Operator3", 0x6571f6},
        {"Operator4", 0xf3751b},
    };
    for (const auto& [k, v] : defaults)
        colors_[k] = rgb(v);
    colors_["GridLineBase"] = SkColorSetARGB(0x3f, 0x00, 0x04, 0x08);
    colors_["ArrangerGridTiles"] = SkColorSetARGB(0x11, 0x00, 0x00, 0x0f);
    colors_["ShadowDark"] = SkColorSetARGB(0x54, 0x03, 0x03, 0x09);
}

void Theme::useBuiltin(bool dark)
{
    Theme fresh;
    fresh.metrics = metrics;
    if (dark)
    {
        // VAMP graphite: crimson denotes selection/active controls; semantic play, record and alert colours remain distinct.
        const std::pair<const char*, uint32_t> overrides[] = {
            {"Desktop", 0x141416}, {"SurfaceArea", 0x1b1b1f}, {"SurfaceBackground", 0x29292e},
            {"SurfaceHighlight", 0x39393d}, {"DetailViewBackground", 0x242428}, {"ControlBackground", 0x414148},
            {"ControlForeground", 0xf5f5f5}, {"ControlDisabled", 0x303036}, {"ControlTextBack", 0x202024},
            {"ControlFillHandle", 0xa2a2ab}, {"ControlOnForeground", 0xffffff}, {"ControlOffForeground", 0xf5f5f5},
            {"ControlContrastFrame", 0x101013}, {"ControlSelectionFrame", 0xf16b7b}, {"TextDisabled", 0x96969f},
            {"ChosenDefault", 0xb92c43}, {"ViewControlOn", 0xb92c43}, {"ViewControlOff", 0x29292e},
            {"SelectionBackground", 0x8f2639}, {"SelectionForeground", 0xffffff}, {"StandbySelectionBackground", 0x55303b},
            {"SelectionFrame", 0xf16b7b}, {"ClipSlotButton", 0xbfc1c9}, {"SceneContrast", 0x777780},
            {"BrowserBar", 0x29292e}, {"TreeRowCategoryForeground", 0xd7d7de}, {"TreeColumnHeadBackground", 0x39393d},
            {"TreeColumnHeadForeground", 0xf5f5f5}, {"TreeColumnHeadControl", 0xa5a5ad},
            {"DisplayBackground", 0x19191d}, {"MeterBackground", 0x111114}, {"LoopColor", 0xf16b7b},
            {"TransportOffBackground", 0x29292e}, {"TransportOffForeground", 0xf5f5f5},
            {"TransportSelectionBackground", 0x414148}, {"Poti", 0xdde0e8}, {"PotiNeedle", 0xf16b7b},
            {"DeactivatedPoti", 0x777780}, {"ArrangementRulerMarkings", 0xdde0e8}, {"GridLabel", 0xdde0e8},
            {"WaveformColor", 0xe0e2e8}, {"ScrollbarInnerHandle", 0x777780}, {"MainViewFocusIndicator", 0xdc3545},
            {"RetroDisplayBackground", 0x141416}, {"RetroDisplayForeground", 0xf16b7b},
        };
        fresh.colors_["GridLineBase"] = SkColorSetARGB(0x42, 0xff, 0xff, 0xff);
        fresh.colors_["ArrangerGridTiles"] = SkColorSetARGB(0x09, 0xff, 0xff, 0xff);
        for (const auto& [key, value] : overrides) fresh.colors_[key] = rgb(value);
        fresh.sourceName = "Built-in Dark";
    }
    *this = std::move(fresh);
}

bool Theme::loadAsk(const std::string& path)
{
    auto xml = juce::XmlDocument::parse(juce::File(juce::String::fromUTF8(path.c_str())));
    if (xml == nullptr)
        return false;
    const auto* theme = xml->getChildByName("Theme");
    if (theme == nullptr)
        return false;

    // Only the first occurrence of a key wins (meter sub-themes repeat names).
    std::unordered_map<std::string, bool> seen;
    for (const auto* e : theme->getChildIterator())
    {
        SkColor c;
        const auto key = e->getTagName().toStdString();
        if (! seen[key] && parseHex(e->getStringAttribute("Value"), c))
        {
            colors_[key] = c;
            seen[key] = true;
        }
    }
    sourceName = juce::File(juce::String::fromUTF8(path.c_str())).getFileNameWithoutExtension().toStdString();
    return true;
}

SkColor Theme::color(const std::string& token) const
{
    if (auto it = colors_.find(token); it != colors_.end())
        return it->second;
    return SK_ColorMAGENTA; // makes missing tokens obvious during development
}

SkColor Theme::paletteColor(int index)
{
    return rgb(model::livePaletteColour(index));
}

} // namespace sonora::ui
