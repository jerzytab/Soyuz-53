#pragma once

// Dzwieki z epoki liczone w kodzie, bez plikow: Sputnik, radio, alarm, start rakiety

#include <SFML/Audio.hpp>
#include "Jukebox.h"
#include "Main.h"
#include <math.h>
#include <random>
#include <vector>

using namespace std;
using namespace sf;

const unsigned SAMPLE_RATE = 44100;

// wave(t) zwraca wychylenie od -1 do 1 dla czasu t w sekundach
template <typename Wave>
void fillBuffer(SoundBuffer &buffer, float seconds, Wave wave)
{
    vector<Int16> samples(size_t(seconds * SAMPLE_RATE));
    for (size_t i = 0; i < samples.size(); i++)
        samples[i] = 32000 * max(-1.f, min(1.f, float(wave(float(i) / SAMPLE_RATE))));
    buffer.loadFromSamples(samples.data(), samples.size(), 1, SAMPLE_RATE);
}

inline float tone(float t, float frequency)
{
    return sin(2 * 3.14159265f * frequency * t);
}

// Glosnosc 0-1 z krotkim narastaniem i opadaniem, zeby dzwiek nie trzaskal na brzegach
inline float fade(float t, float length, float edge = 0.008f)
{
    return max(0.f, min(1.f, min(t, length - t) / edge));
}

struct Sounds
{
    SoundBuffer sputnikBuffer, alarmBuffer, radioBuffer, keyBuffer, countBuffer, launchBuffer,
        hitBuffer, saucerBuffer, projectorBuffer, bellBuffer, fanfareBuffer, dashBuffer, salvoBuffer;
    Sound sputnik, alarm, radio, key, count, launch, hit, saucer, projector, bell, fanfare, dash, salvo;
    Jukebox music; // ma wlasna glosnosc

    Sounds()
    {
        mt19937 random(1957);
        auto noise = [&]() { return random() / 2147483648.f - 1; };

        // Seria pikniec, potem cisza; w tle szum i trzaski radia
        float crackle = 0;
        fillBuffer(sputnikBuffer, 9, [&](float t)
        {
            float beat = fmod(t, 0.6f);
            float beep = t < 4.8f && beat < 0.3f ? tone(t, 1000) * fade(beat, 0.3f) : 0;
            if (random() % 9000 == 0) crackle = 1;
            crackle *= 0.995f;
            return (beep * 0.6f + noise() * (0.03f + 0.35f * crackle)) * fade(t, 9);
        });
        fillBuffer(alarmBuffer, 3.6f, [&](float t) // trzy sygnaly
        {
            float half = fmod(t, 0.6f), pitch = fmod(t, 1.2f) < 0.6f ? 440 : 587;
            return (tone(t, pitch) + tone(t, pitch * 3) / 3) * 0.6f * fade(half, 0.6f, 0.02f);
        });
        fillBuffer(radioBuffer, 0.35f, [&](float t)
        {
            float chirp = t > 0.2f ? tone(t, 1400) * 0.5f * fade(t - 0.2f, 0.15f) : 0;
            return chirp + noise() * 0.35f * fade(t, 0.22f);
        });
        fillBuffer(keyBuffer, 0.03f, [&](float t) { return noise() * 0.7f * exp(-t * 200); });
        fillBuffer(countBuffer, 0.25f, [&](float t) { return tone(t, 660) * 0.7f * fade(t, 0.25f); });
        float rumble = 0;
        fillBuffer(launchBuffer, 3, [&](float t)
        {
            rumble += (noise() - rumble) * 0.04f;
            return rumble * 2.6f * min(1.f, t * 4) * min(1.f, 3 - t);
        });

        // Uderzenie bebna i blachy na ciecia montazowe
        fillBuffer(hitBuffer, 0.7f, [&](float t)
        {
            float drum = tone(t, 48 + 30 * exp(-t * 12)) * exp(-t * 6);
            return (drum * 0.75f + noise() * 0.3f * exp(-t * 30)) * fade(t, 0.7f, 0.004f);
        });
        // Statek obcych jak na tereminie: plynny ton z drzeniem
        float phase = 0;
        fillBuffer(saucerBuffer, 3, [&](float t)
        {
            float pitch = 380 + 260 * sin(t * 1.6f) + 22 * sin(t * 38);
            phase += pitch / SAMPLE_RATE;
            return (tone(phase, 1) + tone(phase, 2) * 0.25f) * 0.6f * fade(t, 3, 0.3f);
        });
        fillBuffer(projectorBuffer, 1, [&](float t) // terkot projektora
        {
            return noise() * (0.08f + 0.6f * exp(-fmod(t, 1 / 16.f) * 160));
        });

        fillBuffer(bellBuffer, 5, [&](float t) // dzwon zalobny
        {
            float ring = 0;
            for (auto part : {Vector2f(0.5f, 0.8f), Vector2f(1, 1.2f), Vector2f(1.19f, 1.6f), Vector2f(1.5f, 2.2f), Vector2f(2, 2.6f), Vector2f(2.74f, 4)})
                ring += tone(t, 130 * part.x) * exp(-t * part.y);
            return ring * 0.19f * fade(t, 5, 0.004f);
        });

        fillBuffer(fanfareBuffer, 3.4f, [&](float t) // fanfara zwyciestwa
        {
            float sum = 0;
            for (auto note : {Vector3f(0, 392, 0.18f), Vector3f(0.2f, 392, 0.18f), Vector3f(0.4f, 523, 0.36f), Vector3f(0.8f, 659, 0.36f),
                              Vector3f(1.2f, 784, 0.5f), Vector3f(1.7f, 659, 0.2f), Vector3f(1.9f, 1047, 1.5f), Vector3f(1.9f, 784, 1.5f), Vector3f(1.9f, 523, 1.5f)})
            {
                float at = t - note.x;
                if (at < 0 || at > note.z)
                    continue;
                float brass = 0;
                for (int k = 1; k <= 5; k++)
                    brass += tone(at, note.y * k) / k;
                sum += brass * fade(at, note.z, 0.03f) * (0.7f + 0.3f * exp(-at * 8));
            }
            return sum * 0.17f;
        });

        float wind = 0;
        fillBuffer(dashBuffer, 0.35f, [&](float t) // swist uniku
        {
            wind += (noise() - wind) * (0.08f + 0.5f * exp(-t * 9));
            return wind * 1.3f * fade(t, 0.35f, 0.03f);
        });
        // Wycie «Катюши»: rakiety startuja jedna po drugiej, kazda z opadajacym tonem
        fillBuffer(salvoBuffer, 2.2f, [&](float t)
        {
            float sum = 0;
            for (int i = 0; i < 10; i++)
            {
                float at = t - i * 0.09f;
                if (at < 0 || at > 1.2f)
                    continue;
                float pitch = 520 + i % 3 * 70, sweep = pitch * at + 160 * sin(at * 2.6f) / 2.6f; // calka z opadajacej czestotliwosci
                sum += (tone(sweep, 1) + tone(sweep, 2.01f) * 0.4f + noise() * 0.5f) * exp(-at * 2.2f) * fade(at, 1.2f, 0.04f);
            }
            return sum * 0.17f;
        });

        attach(sputnik, sputnikBuffer, 18, true);
        attach(alarm, alarmBuffer, 22);
        attach(radio, radioBuffer, 40);
        attach(key, keyBuffer, 35);
        attach(count, countBuffer, 45);
        attach(launch, launchBuffer, 90);
        attach(hit, hitBuffer, 85);
        attach(saucer, saucerBuffer, 28);
        attach(bell, bellBuffer, 80);
        attach(fanfare, fanfareBuffer, 70);
        attach(dash, dashBuffer, 60);
        attach(salvo, salvoBuffer, 75);
        attach(projector, projectorBuffer, 9, true);
    }

    // percent: 0-100, wspolna glosnosc wszystkich efektow, bez muzyki
    void setVolume(float percent)
    {
        for (auto &sound : loudness)
            sound.first->setVolume(sound.second * percent / 100);
    }

    // Pauza zatrzymuje to, co akurat gra, i tylko to potem wznawia
    void hold()
    {
        for (auto &sound : loudness)
            if (sound.first->getStatus() == Sound::Playing)
            {
                sound.first->pause();
                held.push_back(sound.first);
            }
    }
    void resume()
    {
        for (Sound *sound : held)
            sound->play();
        held.clear();
    }

    private:
    vector<Sound *> held;
    vector<pair<Sound *, float>> loudness; // glosnosc kazdego dzwieku przy 100%

    void attach(Sound &sound, SoundBuffer &buffer, float volume, bool loop = false)
    {
        sound.setBuffer(buffer);
        sound.setVolume(volume);
        loudness.push_back({&sound, volume});
        sound.setLoop(loop);
    }
};
