#pragma once

// Narzedzia do kolazu z plakatow: wycinki, kamera, swiatlo i faktura druku

#include "Soviet.h"
#include <random>
#include <string>

using namespace std;
using namespace sf;

struct Poster
{
    Texture texture;

    Poster(const string &file, bool repeated = false)
    {
        texture.loadFromFile("images/" + file);
        texture.setSmooth(true);
        texture.setRepeated(repeated);
        if (!repeated)
            texture.generateMipmap();
    }

    float width() const { return texture.getSize().x; }
    float height() const { return texture.getSize().y; }

    void draw(RenderTarget &target, float x, float y, float scale, Color color = Color::White) const
    {
        Sprite sprite(texture);
        sprite.setPosition(x, y);
        sprite.setScale(scale, scale);
        sprite.setColor(color);
        target.draw(sprite);
    }

    // x, y to srodek
    void drawMiddle(RenderTarget &target, float x, float y, float scale, float angle = 0) const
    {
        Sprite sprite(texture);
        sprite.setOrigin(width() / 2, height() / 2);
        sprite.setPosition(x, y);
        sprite.setScale(scale, scale);
        sprite.setRotation(angle);
        target.draw(sprite);
    }
};

// Liczba 0-1 stala przez 1/12 s: obraz drga skokami jak stara tasma
inline float filmNoise(float t, int which)
{
    return mt19937(int(t * 12) * 31 + which)() / 4294967296.f;
}

// Kamera nad plakatem; po zniknieciu obiektu wraca zwykly widok
class Camera
{
    RenderTarget &target;
    const View normal;

    public:
    Camera(RenderTarget &target, float x, float y, float zoom, float t, float shake = 1.2f)
        : target(target), normal(target.getView())
    {
        View view = normal;
        view.setSize(normal.getSize() / zoom);
        view.setCenter(x + (filmNoise(t, 1) - 0.5f) * 2 * shake, y + (filmNoise(t, 2) - 0.5f) * 2 * shake);
        target.setView(view);
    }
    ~Camera() { target.setView(normal); }
};

// Dodawane swiatlo: jasne w srodku, gasnie ku brzegowi
inline void drawGlow(RenderTarget &target, float x, float y, float r, Color color)
{
    VertexArray glow(TriangleFan);
    glow.append(Vertex(Vector2f(x, y), color));
    for (int i = 0; i <= 40; i++)
        glow.append(Vertex(Vector2f(x + cos(i * 9 * DEGTORAD) * r, y + sin(i * 9 * DEGTORAD) * r), Color::Black));
    target.draw(glow, BlendAdd);
}

// Ziarno papieru, rysy, migotanie i ciemniejsze brzegi na calym obrazie
class Film
{
    Texture grain;

    public:
    Film()
    {
        const int size = 256;
        mt19937 random(1925);
        Image image;
        image.create(size, size);
        for (int y = 0; y < size; y++)
            for (int x = 0; x < size; x++)
            {
                int light = 255 - (random() % 100 < 3 ? 60 : random() % 34);
                image.setPixel(x, y, Color(light, light, light - light / 28));
            }
        grain.loadFromImage(image);
        grain.setRepeated(true);
    }

    // Sam druk: ziarno papieru i ciemniejsze brzegi, bez migotania
    void drawPrint(RenderTarget &target, int shiftX = 0, int shiftY = 0) const
    {
        const float w = target.getView().getSize().x, h = target.getView().getSize().y;
        Sprite paper(grain, IntRect(shiftX, shiftY, w + 1, h + 1));
        target.draw(paper, BlendMultiply);

        const Color edge(0, 0, 0, 65), clear(0, 0, 0, 0);
        const float side = w * 0.16f;
        VertexArray shade(Quads);
        auto corner = [&](float x, float y, Color color) { shade.append(Vertex(Vector2f(x, y), color)); };
        corner(0, 0, edge); corner(side, 0, clear); corner(side, h, clear); corner(0, h, edge);
        corner(w, 0, edge); corner(w - side, 0, clear); corner(w - side, h, clear); corner(w, h, edge);
        target.draw(shade);
    }

    void draw(RenderTarget &target, float t) const
    {
        drawPrint(target, filmNoise(t, 4) * 256, filmNoise(t, 5) * 256);

        Color flicker(0, 0, 0, 26 * filmNoise(t, 6));
        drawPolygon(target, {{0, 0}, {W, 0}, {W, H}, {0, H}}, flicker);
        for (int i = 0; i < 2; i++)
            if (filmNoise(t, 7 + i) < 0.3f)
            {
                float x = filmNoise(t / 5, 9 + i) * W;
                drawPolygon(target, {{x, 0}, {x + 1.2f, 0}, {x + 3, H}, {x + 1.8f, H}}, Color(255, 250, 230, 70));
            }
    }
};
