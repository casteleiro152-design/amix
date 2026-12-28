#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <array>
#include <atomic>
#include <cstdint>
#include <vector>

struct StageRule
{
    float pan;
    float gain;
    float eqLow;
    float eqMid;
    float eqHigh;
    float reverb;
    juce::uint32 color;
};

inline const std::array<std::array<StageRule, 13>, 6> kGenreRules = {{
    {{
        {   0.0f,  2.0f, -2.0f,  2.0f,  3.0f, 25.0f, 0xfff43f5e },
        {  70.0f, -2.0f, -4.0f,  1.0f,  4.0f, 40.0f, 0xfffb7185 },
        {  60.0f,  0.5f, -2.0f,  3.0f,  2.0f, 30.0f, 0xfff97316 },
        { -70.0f, -2.0f, -3.0f,  1.0f,  1.0f, 20.0f, 0xfffb923c },
        { -50.0f, -2.0f, -4.0f,  1.0f,  3.0f, 25.0f, 0xffeab308 },
        {   0.0f,  2.0f,  4.0f,  1.0f, -2.0f,  5.0f, 0xff8b5cf6 },
        {   0.0f,  2.0f,  4.0f, -2.0f,  1.0f,  0.0f, 0xff06b6d4 },
        { -10.0f,  1.0f, -1.0f,  2.0f,  2.0f, 20.0f, 0xff0ea5e9 },
        {  40.0f, -2.5f, -6.0f,  0.0f,  4.0f, 30.0f, 0xff38bdf8 },
        { -55.0f, -1.0f, -2.0f,  2.0f,  2.0f, 30.0f, 0xff10b981 },
        {  50.0f, -2.0f, -2.0f,  2.0f,  3.0f, 35.0f, 0xffec4899 },
        {  65.0f,  1.5f, -2.0f,  3.0f,  4.0f, 25.0f, 0xff14b8a6 },
        {   0.0f,  0.0f,  0.0f,  0.0f,  0.0f, 20.0f, 0xff38bdf8 }
    }},
    {{
        {   0.0f,  1.0f, -2.0f,  2.0f,  3.0f, 20.0f, 0xfff43f5e },
        {  70.0f, -3.0f, -4.0f,  0.0f,  4.0f, 45.0f, 0xfffb7185 },
        {  65.0f, -1.0f, -2.0f,  3.0f,  2.0f, 25.0f, 0xfff97316 },
        { -75.0f, -2.0f, -3.0f,  1.0f,  1.0f, 15.0f, 0xfffb923c },
        { -50.0f, -2.5f, -4.0f,  0.0f,  3.0f, 30.0f, 0xffeab308 },
        {   0.0f,  1.5f,  3.0f, -2.0f, -4.0f,  5.0f, 0xff8b5cf6 },
        {   0.0f,  2.0f,  4.0f, -3.0f,  1.0f,  0.0f, 0xff06b6d4 },
        {  -8.0f,  1.0f, -1.0f,  2.0f,  2.0f, 25.0f, 0xff0ea5e9 },
        {  40.0f, -2.0f, -6.0f,  0.0f,  4.0f, 35.0f, 0xff38bdf8 },
        { -60.0f, -2.0f, -2.0f,  1.0f,  2.0f, 30.0f, 0xff10b981 },
        {  50.0f, -2.5f, -3.0f,  2.0f,  3.0f, 40.0f, 0xffec4899 },
        {  45.0f, -3.0f, -4.0f,  1.0f,  3.0f, 25.0f, 0xff14b8a6 },
        {   0.0f,  0.0f,  0.0f,  0.0f,  0.0f, 20.0f, 0xff38bdf8 }
    }},
    {{
        {   0.0f,  2.5f, -3.0f,  1.0f,  4.0f, 28.0f, 0xfff43f5e },
        {  80.0f, -2.0f, -4.0f,  0.0f,  5.0f, 50.0f, 0xfffb7185 },
        {  55.0f, -3.0f, -3.0f,  2.0f,  2.0f, 30.0f, 0xfff97316 },
        { -60.0f, -3.5f, -4.0f,  1.0f,  2.0f, 25.0f, 0xfffb923c },
        {  50.0f, -3.0f, -4.0f,  0.0f,  3.0f, 35.0f, 0xffeab308 },
        {   0.0f,  2.0f,  4.0f, -1.0f, -2.0f,  5.0f, 0xff8b5cf6 },
        {   0.0f,  2.5f,  3.0f, -2.0f,  2.0f,  0.0f, 0xff06b6d4 },
        {   0.0f,  1.0f, -2.0f,  2.0f,  3.0f, 30.0f, 0xff0ea5e9 },
        {  65.0f, -3.0f, -6.0f,  0.0f,  4.0f, 40.0f, 0xff38bdf8 },
        { -50.0f, -2.0f, -2.0f,  0.0f,  2.0f, 35.0f, 0xff10b981 },
        {  60.0f, -1.5f, -2.0f,  2.0f,  3.0f, 35.0f, 0xffec4899 },
        { -40.0f, -3.0f, -4.0f,  1.0f,  3.0f, 30.0f, 0xff14b8a6 },
        {   0.0f,  0.0f,  0.0f,  0.0f,  0.0f, 20.0f, 0xff38bdf8 }
    }},
    {{
        {   0.0f,  3.0f, -2.0f,  2.0f,  3.0f, 45.0f, 0xfff43f5e },
        {  75.0f, -1.5f, -4.0f,  1.0f,  4.0f, 60.0f, 0xfffb7185 },
        {  45.0f, -2.5f, -2.0f,  2.0f,  2.0f, 40.0f, 0xfff97316 },
        { -50.0f, -3.5f, -3.0f,  1.0f,  1.0f, 35.0f, 0xfffb923c },
        { -60.0f, -1.0f, -3.0f,  1.0f,  2.0f, 35.0f, 0xffeab308 },
        {   0.0f,  1.0f,  3.0f, -1.0f, -3.0f,  8.0f, 0xff8b5cf6 },
        {   0.0f,  1.0f,  3.0f, -2.0f,  0.0f,  5.0f, 0xff06b6d4 },
        {   0.0f,  0.0f, -1.0f,  1.0f,  2.0f, 45.0f, 0xff0ea5e9 },
        {  50.0f, -4.0f, -6.0f,  0.0f,  3.0f, 40.0f, 0xff38bdf8 },
        {   0.0f,  0.5f,  0.0f,  1.0f,  2.0f, 40.0f, 0xff10b981 },
        { -60.0f, -3.0f, -3.0f,  1.0f,  3.0f, 50.0f, 0xffec4899 },
        {  40.0f, -4.0f, -4.0f,  1.0f,  2.0f, 35.0f, 0xff14b8a6 },
        {   0.0f,  0.0f,  0.0f,  0.0f,  0.0f, 30.0f, 0xff38bdf8 }
    }},
    {{
        {   0.0f,  2.5f, -2.0f,  1.0f,  3.0f, 30.0f, 0xfff43f5e },
        {  60.0f, -2.0f, -4.0f,  0.0f,  3.0f, 45.0f, 0xfffb7185 },
        {  40.0f, -3.0f, -2.0f,  1.0f,  2.0f, 30.0f, 0xfff97316 },
        { -60.0f, -2.0f, -3.0f,  1.0f,  2.0f, 30.0f, 0xfffb923c },
        { -55.0f,  1.0f, -3.0f,  1.0f,  3.0f, 30.0f, 0xffeab308 },
        {   0.0f,  1.0f,  3.0f,  0.0f, -3.0f, 10.0f, 0xff8b5cf6 },
        {   0.0f,  0.0f,  2.0f, -2.0f,  0.0f, 10.0f, 0xff06b6d4 },
        {   0.0f, -1.0f, -2.0f,  1.0f,  2.0f, 35.0f, 0xff0ea5e9 },
        {  50.0f, -3.0f, -5.0f,  0.0f,  3.0f, 35.0f, 0xff38bdf8 },
        {  45.0f,  0.0f, -2.0f,  1.0f,  2.0f, 35.0f, 0xff10b981 },
        { -40.0f, -3.0f, -3.0f,  0.0f,  2.0f, 40.0f, 0xffec4899 },
        {  50.0f, -1.5f, -3.0f,  2.0f,  3.0f, 30.0f, 0xff14b8a6 },
        {   0.0f,  0.0f,  0.0f,  0.0f,  0.0f, 25.0f, 0xff38bdf8 }
    }},
    {{
        {   0.0f,  2.0f, -4.0f,  2.0f,  4.0f, 35.0f, 0xfff43f5e },
        {  85.0f, -1.5f, -5.0f,  1.0f,  5.0f, 55.0f, 0xfffb7185 },
        {  60.0f, -3.0f, -3.0f,  2.0f,  2.0f, 35.0f, 0xfff97316 },
        { -70.0f, -3.0f, -4.0f,  1.0f,  2.0f, 30.0f, 0xfffb923c },
        { -50.0f, -4.0f, -4.0f,  0.0f,  3.0f, 35.0f, 0xffeab308 },
        {   0.0f,  3.0f,  5.0f, -2.0f, -1.0f,  0.0f, 0xff8b5cf6 },
        {   0.0f,  3.5f,  4.0f, -2.0f,  2.0f,  0.0f, 0xff06b6d4 },
        {   0.0f,  1.5f, -2.0f,  2.0f,  3.0f, 25.0f, 0xff0ea5e9 },
        {  70.0f, -1.5f, -6.0f,  1.0f,  5.0f, 35.0f, 0xff38bdf8 },
        { -50.0f, -2.0f, -3.0f,  1.0f,  2.0f, 35.0f, 0xff10b981 },
        {  65.0f,  0.5f, -1.0f,  2.0f,  4.0f, 40.0f, 0xffec4899 },
        { -50.0f, -1.0f, -3.0f,  2.0f,  4.0f, 25.0f, 0xff14b8a6 },
        {   0.0f,  0.0f,  0.0f,  0.0f,  0.0f, 20.0f, 0xff38bdf8 }
    }}
}};

inline const StageRule& getStageRule(int genreIdx, int roleIdx)
{
    const int g = juce::jlimit(0, 5, genreIdx);
    const int r = juce::jlimit(0, 12, roleIdx);
    return kGenreRules[static_cast<size_t>(g)][static_cast<size_t>(r)];
}

inline int detectInstrumentRoleIndex(const juce::String& trackName)
{
    const auto n = trackName.toLowerCase();
    if (n.contains("lead vox") || n.contains("lead vocal") || n.contains("voz principal") ||
        n.contains("vocal principal") || (n.contains("voz") && !n.contains("coro")))
        return 0;
    if (n.contains("coro") || n.contains("backing") || n.contains("bgv") ||
        n.contains("harmony") || n.contains("choir"))
        return 1;
    if (n.contains("solo") || n.contains("guitar lead") || n.contains("guitarra lead") ||
        n.contains("guitarra solo") || n.contains("gtr solo") || n.contains("lead gtr"))
        return 2;
    if (n.contains("electric") || n.contains("guitarra electrica") || n.contains("dist gtr") ||
        n.contains("rhythm gtr") || n.contains("gtr rh") || n.contains("ritmica"))
        return 3;
    if (n.contains("acoustic") || n.contains("acustica") || n.contains("ac gtr") || n.contains("nylon"))
        return 4;
    if (n.contains("bass") || n.contains("bajo") || n.contains("slap"))
        return 5;
    if (n.contains("kick") || n.contains("bombo") || n.contains("bd"))
        return 6;
    if (n.contains("snare") || n.contains("tarola") || n.contains("caja") || n.contains("sd"))
        return 7;
    if (n.contains("overhead") || n.contains("cymbal") || n.contains("hihat") ||
        n.contains("hats") || n.contains("platos"))
        return 8;
    if (n.contains("piano") || n.contains("teclado") || n.contains("keys") ||
        n.contains("rhodes") || n.contains("organ") || n.contains("hammond"))
        return 9;
    if (n.contains("synth") || n.contains("pad") || n.contains("sintetizador") || n.contains("pluck"))
        return 10;
    if (n.contains("conga") || n.contains("bongo") || n.contains("timbal") ||
        n.contains("percussion") || n.contains("perc") || n.contains("shaker"))
        return 11;
    if (n.contains("drum") || n.contains("bateria"))
        return 8;
    if (n.contains("vocal") || n.contains("vox") || n.contains("voz"))
        return 0;
    if (n.contains("guitar") || n.contains("gtr") || n.contains("guitarra"))
        return 3;
    return 12;
}

inline void applyPresetToApvts(juce::AudioProcessorValueTreeState& apvts, int genreIdx, int roleIdx)
{
    const auto& rule = getStageRule(genreIdx, roleIdx);
    auto setF = [&](const char* id, float val)
    {
        if (auto* p = apvts.getParameter(id))
        {
            p->beginChangeGesture();
            p->setValueNotifyingHost(p->convertTo0to1(val));
            p->endChangeGesture();
        }
    };

    if (auto* gp = apvts.getParameter("genre"))
    {
        gp->beginChangeGesture();
        gp->setValueNotifyingHost(gp->convertTo0to1((float)genreIdx));
        gp->endChangeGesture();
    }
    if (auto* rp = apvts.getParameter("role"))
    {
        rp->beginChangeGesture();
        rp->setValueNotifyingHost(rp->convertTo0to1((float)roleIdx));
        rp->endChangeGesture();
    }

    setF("pan", rule.pan);
    setF("gain", rule.gain);
    setF("eqLow", rule.eqLow);
    setF("eqMid", rule.eqMid);
    setF("eqHigh", rule.eqHigh);
    setF("reverb", rule.reverb);
}

struct StageTrackSnapshot
{
    uint64_t id = 0;
    juce::String name;
    juce::Colour colour;
    int genreIdx = 0;
    int roleIdx = 0;
    float pan = 0.0f;
    float gain = 0.0f;
    float eqLow = 0.0f;
    float eqMid = 0.0f;
    float eqHigh = 0.0f;
    float reverb = 20.0f;
    bool muted = false;
    float outPeak = 0.0f;
};

class StageHub
{
public:
    struct Entry
    {
        uint64_t id = 0;
        juce::AudioProcessorValueTreeState* apvts = nullptr;
        std::atomic<float>* outPeakL = nullptr;
        std::atomic<float>* outPeakR = nullptr;
        juce::String trackName;
        juce::Colour trackColour;
    };

    uint64_t registerInstance(juce::AudioProcessorValueTreeState* apvts,
                              std::atomic<float>* peakL,
                              std::atomic<float>* peakR)
    {
        const juce::ScopedLock sl(lock);
        const uint64_t newId = nextId++;
        Entry e;
        e.id = newId;
        e.apvts = apvts;
        e.outPeakL = peakL;
        e.outPeakR = peakR;
        e.trackName = "Pista " + juce::String((int)entries.size() + 1);
        entries.push_back(e);
        return newId;
    }

    void unregisterInstance(uint64_t id)
    {
        const juce::ScopedLock sl(lock);
        entries.erase(
            std::remove_if(entries.begin(), entries.end(),
                           [id](const Entry& e) { return e.id == id; }),
            entries.end());
    }

    void updateTrackInfo(uint64_t id, const juce::String& name, juce::Colour col)
    {
        const juce::ScopedLock sl(lock);
        for (auto& e : entries)
        {
            if (e.id == id)
            {
                if (name.isNotEmpty())
                    e.trackName = name;
                e.trackColour = col;
                break;
            }
        }
    }

    int getGlobalGenre() const { return globalGenre.load(); }

    void setGlobalGenreAndApplyAll(int genreIdx)
    {
        const int g = juce::jlimit(0, 5, genreIdx);
        globalGenre.store(g);

        std::vector<juce::AudioProcessorValueTreeState*> targets;
        {
            const juce::ScopedLock sl(lock);
            for (const auto& e : entries)
                if (e.apvts != nullptr)
                    targets.push_back(e.apvts);
        }

        for (auto* apvts : targets)
        {
            const int roleIdx = (int)apvts->getRawParameterValue("role")->load();
            applyPresetToApvts(*apvts, g, roleIdx);
        }
    }

    std::vector<StageTrackSnapshot> getSnapshots() const
    {
        const juce::ScopedLock sl(lock);
        std::vector<StageTrackSnapshot> list;
        list.reserve(entries.size());

        for (const auto& e : entries)
        {
            if (e.apvts == nullptr) continue;
            StageTrackSnapshot s;
            s.id = e.id;
            s.name = e.trackName;
            s.colour = e.trackColour;
            s.genreIdx = (int)e.apvts->getRawParameterValue("genre")->load();
            s.roleIdx = (int)e.apvts->getRawParameterValue("role")->load();
            s.pan = e.apvts->getRawParameterValue("pan")->load();
            s.gain = e.apvts->getRawParameterValue("gain")->load();
            s.eqLow = e.apvts->getRawParameterValue("eqLow")->load();
            s.eqMid = e.apvts->getRawParameterValue("eqMid")->load();
            s.eqHigh = e.apvts->getRawParameterValue("eqHigh")->load();
            s.reverb = e.apvts->getRawParameterValue("reverb")->load();
            s.muted = e.apvts->getRawParameterValue("mute")->load() > 0.5f;
            if (e.outPeakL != nullptr && e.outPeakR != nullptr)
                s.outPeak = juce::jmax(e.outPeakL->load(), e.outPeakR->load());
            list.push_back(s);
        }
        return list;
    }

    juce::AudioProcessorValueTreeState* findApvts(uint64_t id) const
    {
        const juce::ScopedLock sl(lock);
        for (const auto& e : entries)
            if (e.id == id)
                return e.apvts;
        return nullptr;
    }

    juce::String getTrackName(uint64_t id) const
    {
        const juce::ScopedLock sl(lock);
        for (const auto& e : entries)
            if (e.id == id)
                return e.trackName;
        return {};
    }

private:
    juce::CriticalSection lock;
    std::vector<Entry> entries;
    uint64_t nextId = 1;
    std::atomic<int> globalGenre { 0 };
};