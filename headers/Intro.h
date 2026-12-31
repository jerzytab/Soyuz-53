#pragma once

// Historia z README zmontowana z plakatow z epoki, potem odliczanie i start.
// Wycinki leza w images/intro, opis plakatow jest w README

#include "Soviet.h"
#include "Sounds.h"
#include <string>

using namespace std;
using namespace sf;

const float BAND = 610; // od tej wysokosci w dol jest pas z podpisem

struct Poster
{
    Texture texture;

    Poster(const string &file, bool repeated = false)
    {
        texture.loadFromFile("images/intro/" + file);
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

struct StoryArt
{
    Poster procession{"procession.jpg"}, march{"march.jpg"}, star{"star.png"};         // Moor
    Poster field{"field.jpg"}, hand{"hand.png"}, plane{"plane.png"}, beam{"beam.jpg", true}; // Dobrolot
    Poster saucer{"saucer.png"};                                                       // smiglo i spadochron
    Poster sky{"sky.jpg"}, bomber{"bomber.png"}, pilots{"pilots.png"}, crew{"crew.png"}; // Klucis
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

// Obracajace sie ostre promienie gwiazdy
inline void drawBlaze(RenderTarget &target, float x, float y, float r, Color color, float turn)
{
    VertexArray rays(Triangles);
    for (int i = 0; i < 12; i++)
    {
        float a = (turn + i * 30) * DEGTORAD, length = i % 2 ? r * 0.55f : r;
        rays.append(Vertex(Vector2f(x + cos(a - 0.09f) * 8, y + sin(a - 0.09f) * 8), color));
        rays.append(Vertex(Vector2f(x + cos(a + 0.09f) * 8, y + sin(a + 0.09f) * 8), color));
        rays.append(Vertex(Vector2f(x + cos(a) * length, y + sin(a) * length), Color::Black));
        rays.append(Vertex(Vector2f(x, y), color));
        rays.append(Vertex(Vector2f(x + cos(a - 0.12f) * length * 0.7f, y + sin(a - 0.12f) * length * 0.7f), Color::Black));
        rays.append(Vertex(Vector2f(x + cos(a + 0.12f) * length * 0.7f, y + sin(a + 0.12f) * length * 0.7f), Color::Black));
    }
    target.draw(rays, BlendAdd);
}

// Kropkowany snop swiatla z plakatu "Dobrolot", od punktu do ziemi
inline void drawBeam(RenderTarget &target, const Poster &beam, float x, float y, float ground, float half, float t)
{
    Color top(255, 255, 255, 120), bottom(255, 255, 255, 190 + 50 * sin(t * 9));
    const int strips = 16; // waskie paski, zeby faktura sie nie wykrzywiala
    VertexArray light(Triangles);
    for (int i = 0; i < strips; i++)
    {
        float y0 = y + (ground - y) * i / strips, y1 = y + (ground - y) * (i + 1) / strips;
        float w0 = 14 + (half - 14) * i / strips, w1 = 14 + (half - 14) * (i + 1) / strips;
        auto shade = [&](float k) { Color c = top; c.a = top.a + (bottom.a - top.a) * k; return c; };
        auto corner = [&](float px, float py, float k)
        {
            return Vertex(Vector2f(px, py), shade(k), Vector2f(120 + (px - x) * 0.9f, 40 + (py - y) * 0.9f - t * 90));
        };
        Vertex a = corner(x - w0, y0, float(i) / strips), b = corner(x + w0, y0, float(i) / strips);
        Vertex c = corner(x - w1, y1, float(i + 1) / strips), d = corner(x + w1, y1, float(i + 1) / strips);
        for (const Vertex &v : {a, b, c, b, c, d})
            light.append(v);
    }
    target.draw(light, &beam.texture);
    for (float side : {-1.f, -0.35f, 0.35f, 1.f})
        drawPolygon(target, {{x + side * 14 - 1, y}, {x + side * 14 + 1, y}, {x + side * half + 2, ground}, {x + side * half - 2, ground}}, CREAM);
}

// Sceny. shot - numer ujecia, t - sekundy od poczatku ujecia, left - ile zostalo do konca sceny

inline void drawStarOverMoscow(RenderTarget &target, const StoryArt &art, int shot, float t, float)
{
    const float scale = max(0.95f, W * 1.1f / art.procession.width());
    const float width = art.procession.width() * scale;
    const float starX = 45 * scale, starY = 66 * scale;

    float zoom = 1.01f, x = W / 2;
    if (shot == 0)
        zoom = 2.5f - t * 0.25f;
    if (shot == 1)
        x = width - W / 2 - 4 - (width - W - 8) * min(1.f, t / 2.6f);
    if (shot == 2)
        zoom = 1.45f + t * 0.1f;
    if (shot != 1)
        x = W / 2 / zoom + 3;

    Camera camera(target, x, H / 2 / zoom + 3, zoom, t);
    art.procession.draw(target, 0, 0, scale);
    float beat = 0.75f + 0.25f * sin(t * 8) - 0.15f * filmNoise(t, 3);
    drawGlow(target, starX, starY, 260 * beat, Color(120, 70, 10));
    drawBlaze(target, starX, starY, 330 * beat, Color(170, 120, 40), t * 14);
}

inline void drawAlienShip(RenderTarget &target, const StoryArt &art, int shot, float t, float)
{
    const float scale = max(0.6f, W / art.field.width()) * 1.02f;
    const float left = (W - art.field.width() * scale) / 2, top = BAND + 16 - art.field.height() * scale;
    const float x = left + 950 * scale;

    float zoom = 1, cameraY = H / 2;
    if (shot == 2)
    {
        zoom = 1.7f - 0.08f * t;
        cameraY = 60 + H / 2 / zoom;
    }
    Camera camera(target, shot == 2 ? x : W / 2, cameraY, zoom, t, shot == 1 && t < 0.4f ? 9 : 1.2f);
    art.field.draw(target, left, top, scale);

    if (shot == 0)
        art.plane.drawMiddle(target, -260 + (x + 260) * easeOut(t / 1.5f), 170 + sin(t * 5) * 5, 0.62f, -3 + 3 * t);
    else
    {
        float shipX = x + sin(t * 1.7f) * 22, shipY = 165 + sin(t * 2.6f) * 9;
        if (shot == 2 || t > 0.35f)
            drawBeam(target, art.beam, shipX, shipY + 38, top + 1130 * scale, 230 * scale + 40, t);
        const float tilt = sin(t * 2.1f) * 4;
        art.saucer.drawMiddle(target, shipX, shipY, 0.62f, tilt);
        Transform turn;
        turn.rotate(tilt, shipX, shipY);
        for (int i = -3; i <= 3; i++) // swiatla biegnace po krawedzi
            if ((int(t * 9) + i + 3) % 3 == 0)
            {
                Vector2f lamp = turn.transformPoint(shipX + i * 58, shipY + 34 + 27 * sqrt(1 - i * i / 12.5f));
                drawGlow(target, lamp.x, lamp.y, 22, Color(255, 200, 90));
            }
    }
    // Dlon chlopa jest przed snopem
    art.hand.draw(target, left + 1389.6f * scale, top + 906 * scale, scale);
    if (shot == 1 && t < 0.25f)
        drawPolygon(target, {{-20, -20}, {W + 20, -20}, {W + 20, H}, {-20, H}}, Color(255, 250, 230, 255 * (1 - t / 0.25f)));
}

inline void drawReturn(RenderTarget &target, const StoryArt &art, int shot, float t, float left)
{
    const float scale = 0.95f, width = art.march.width() * scale;
    const float starX = 2931 * scale, starY = 76 * scale;

    if (shot == 0)
    {
        Camera camera(target, W / 2 + 4 + (width - W) * 0.62f * easeOut(t / 3), H / 2 + 3, 1.01f, t);
        art.march.draw(target, 0, 0, scale);
        return;
    }
    if (shot == 1)
    {
        float zoom = 1.25f + t * 0.12f;
        Camera camera(target, width - W / 2 / zoom - 3, H / 2 / zoom + 3, zoom, t);
        art.march.draw(target, 0, 0, scale);
        drawRays(target, starX, starY, 20, Color(244, 184, 52, 45), t * 12);
        art.star.drawMiddle(target, starX, starY, scale * (1.12f + 0.12f * sin(t * 9)));
        return;
    }
    // Gwiazda rosnie, az zaleje caly ekran czerwienia
    Camera camera(target, W / 2, H / 2, 1, t);
    target.clear(CREAM);
    drawRays(target, W / 2, 300, 20, GOLD, t * 14);
    float scaleNow = 1.5f + t * 0.45f + 0.08f * sin(t * 9), flood = 1 - left / 0.5f;
    if (flood < 0)
        art.star.drawMiddle(target, W / 2, 300, scaleNow, sin(t * 1.3f) * 5);
    else
        drawStar(target, W / 2, 300, 95 * (scaleNow + 60 * flood * flood * flood), Color(222, 78, 68));
}

inline void drawMission(RenderTarget &target, const StoryArt &art, int shot, float t, float)
{
    Camera camera(target, W / 2, H / 2, 1, t);
    if (shot == 2)
    {
        target.clear(RED);
        drawRays(target, W * 0.46f, 320, 24, DARK_RED, t * 10);
        drawStar(target, W * 0.46f, 320, 270 + t * 14, GOLD);
    }
    else
    {
        float scale = W * 1.1f / art.sky.width();
        art.sky.draw(target, -20 - t * 8, -20, scale);
    }

    // Im blizej widza, tym szybciej przesuwa sie warstwa
    float crewScale = 0.72f + 0.012f * t;
    float crewX = W + 4 - art.crew.width() * crewScale, crewY = BAND + 40 - art.crew.height() * crewScale;
    if (shot == 0)
    {
        art.bomber.draw(target, W * 0.52f - t * 55, 30 - t * 6, 0.52f);
        art.pilots.draw(target, -4 - t * 22, 78, 0.7f);
    }
    if (shot == 1)
    {
        art.bomber.draw(target, W * 0.12f - t * 75, 70 - t * 10, 0.6f);
        art.crew.draw(target, crewX, crewY, crewScale);
    }
    if (shot == 2)
    {
        art.pilots.draw(target, -60 * (1 - easeOut(t / 0.5f)) - 4, 190, 0.56f);
        art.crew.draw(target, crewX + 60 * (1 - easeOut(t / 0.5f)), crewY, crewScale);
    }
}

struct Plate
{
    const char *heading, *russian, *english;
    void (*draw)(RenderTarget &, const StoryArt &, int, float, float);
    float cuts[2];         // sekundy, w ktorych zmienia sie ujecie
    Sound Sounds::*reveal; // dzwiek drugiego ujecia
};

const Plate STORY[] = {
    {"1953", "НАД МОСКВОЙ ПРОЛЕТЕЛА\nВИФЛЕЕМСКАЯ ЗВЕЗДА.", "The Star of Bethlehem flew over Moscow.", drawStarOverMoscow, {1.8f, 4.4f}, &Sounds::hit},
    {"2003", "УЧЁНЫЕ УСТАНОВИЛИ:\nЭТО БЫЛ КОРАБЛЬ ПРИШЕЛЬЦЕВ.", "Scientists found out: it was an alien ship.", drawAlienShip, {1.8f, 4.2f}, &Sounds::saucer},
    {"2053", "ПО РАСЧЁТАМ, ОН ВЕРНЁТСЯ\nВ 2053 ГОДУ.", "By their calculations it will return in 2053.", drawReturn, {2.4f, 4.4f}, &Sounds::hit},
    {"СОЮЗ-53", "ВАША ЗАДАЧА -\nДОГНАТЬ ЕГО. УДАЧИ, ЭКИПАЖ!", "Your mission: catch up with it. Good luck, crew!", drawMission, {2.4f, 4.6f}, &Sounds::hit},
};

const float CARD_TIME = 0.9f;  // czerwona plansza z haslem przed scena
const float SCENE_TIME = 7;

// Czerwona plansza: haslo uderza w ekran w rytm bebna
inline void drawCard(RenderTarget &target, const Font &font, const string &heading, float t)
{
    Camera camera(target, W / 2, H / 2, 1, t, t < 0.3f ? 6 : 1.2f);
    target.clear(RED);
    drawRays(target, W / 2, H / 2, 24, DARK_RED, t * 10);
    float size = 1 + 1.2f * (1 - easeOut(t / 0.16f)) + t * 0.05f;
    View view = target.getView();
    view.setSize(view.getSize() / size);
    target.setView(view);
    drawPolygon(target, {{-W, 330}, {2 * W, 250}, {2 * W, 480}, {-W, 560}}, CREAM);
    drawPolygon(target, {{-W, 572}, {2 * W, 492}, {2 * W, 504}, {-W, 584}}, GOLD);
    drawLabel(target, font, heading, 170, W / 2, 300, RED, 0.5);
}

inline void drawCaption(RenderTarget &target, const Font &font, const Plate &plate, const String &typed)
{
    Text measure(utf8(plate.heading), font, 64);
    measure.setStyle(Text::Bold);
    const float block = measure.getLocalBounds().width + 110;

    drawPolygon(target, {{0, BAND + 12}, {W, BAND - 14}, {W, H}, {0, H}}, INK);
    drawPolygon(target, {{0, BAND + 22}, {W, BAND - 4}, {W, H}, {0, H}}, CREAM);
    drawPolygon(target, {{0, BAND + 22}, {block + 30, BAND + 21}, {block - 10, H}, {0, H}}, RED);
    drawLabel(target, font, plate.heading, 64, 48, 670, CREAM);
    drawText(target, font, typed, 36, block + 45, 645, INK);
    drawLabel(target, font, plate.english, 19, block + 45, 745, DARK_RED);
    drawLabel(target, font, "ENTER - ДАЛЕЕ   ESC - ПРОПУСТИТЬ", 14, W - 30, 772, DARK_RED, 1);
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

    void draw(RenderTarget &target, float t) const
    {
        Sprite paper(grain, IntRect(filmNoise(t, 4) * 256, filmNoise(t, 5) * 256, W, H));
        target.draw(paper, BlendMultiply);

        Color flicker(0, 0, 0, 26 * filmNoise(t, 6));
        drawPolygon(target, {{0, 0}, {W, 0}, {W, H}, {0, H}}, flicker);
        for (int i = 0; i < 2; i++)
            if (filmNoise(t, 7 + i) < 0.3f)
            {
                float x = filmNoise(t / 5, 9 + i) * W;
                drawPolygon(target, {{x, 0}, {x + 1.2f, 0}, {x + 3, H}, {x + 1.8f, H}}, Color(255, 250, 230, 70));
            }

        const Color edge(0, 0, 0, 65), clear(0, 0, 0, 0);
        const float side = W * 0.16f;
        VertexArray shade(Quads);
        auto corner = [&](float x, float y, Color color) { shade.append(Vertex(Vector2f(x, y), color)); };
        corner(0, 0, edge); corner(side, 0, clear); corner(side, H, clear); corner(0, H, edge);
        corner(W, 0, edge); corner(W - side, 0, clear); corner(W - side, H, clear); corner(W, H, edge);
        target.draw(shade);
    }
};

// Plakat z menu trzy razy obok siebie, po jednym na kazda sekunde; potem rakiety wylatuja z papieru
inline void drawCountdown(RenderTarget &target, const Font &font, const Poster &orbit, const Poster &rocket, float t)
{
    const float panel = W / 3, flight = max(0.f, t - 3);
    const float scale = max(H / orbit.height(), panel / orbit.width()) * 1.02f;
    float shake = flight > 0 ? 7 * max(0.f, 1 - flight / 1.2f) : t - int(t) < 0.2f ? 5 : 1.2f;
    Camera camera(target, W / 2, H / 2, 1.02f, t, shake);
    target.clear(RED);
    drawRays(target, W / 2, H / 2, 24, DARK_RED, t * 10);

    const float cut = (orbit.width() * scale - panel) / 2 / scale; // ile plakatu wystaje poza kolumne
    for (int i = 0; i < 3 && i <= int(t); i++)
    {
        float drop = -H * (1 - easeOut((t - i) / 0.25f));
        Sprite sheet(orbit.texture, IntRect(cut, 0, orbit.width() - 2 * cut, orbit.height()));
        sheet.setPosition(i * panel, drop - 8);
        sheet.setScale(scale, scale);
        target.draw(sheet);
        if (i > 0)
            drawPolygon(target, {{i * panel - 3, drop - 20}, {i * panel + 3, drop - 20}, {i * panel + 3, drop + H + 20}, {i * panel - 3, drop + H + 20}}, CREAM);
    }
    for (int i = 0; i < 3 && i <= int(t); i++)
    {
        float drop = -H * (1 - easeOut((t - i) / 0.25f));
        float way = 900 * max(0.f, flight - i * 0.12f) * max(0.f, flight - i * 0.12f);
        float x = i * panel - cut * scale + way * 0.42f, y = drop - 8 - way * 0.91f; // wzdluz osi rakiety
        if (flight > 0)
        {
            Vector2f tail(x + 180 * scale, y + 712 * scale);
            float length = 170 + 60 * filmNoise(t * 3, 20 + i);
            for (float k : {1.f, 0.6f})
                drawPolygon(target, {{tail.x - 20 * k, tail.y - 9 * k}, {tail.x + 20 * k, tail.y + 9 * k},
                                     {tail.x - 0.42f * length * k, tail.y + 0.91f * length * k}}, k == 1 ? RED : GOLD);
            drawGlow(target, tail.x, tail.y, 150, Color(190, 110, 40));
        }
        rocket.draw(target, x, y, scale);
    }

    if (flight == 0)
        for (int i = 0; i <= int(t); i++)
        {
            float x = (i + 0.5f) * panel, size = 1 + 0.5f * (1 - easeOut((t - i) / 0.15f));
            drawPolygon(target, {{i * panel, 610}, {(i + 1) * panel, 580}, {(i + 1) * panel, 760}, {i * panel, 790}}, i == int(t) ? RED : DARK_RED);
            drawLabel(target, font, to_string(3 - i), 130 * size, x, 685 - 78 * size, CREAM, 0.5);
        }
    else
    {
        float x = -W * (1 - easeOut(flight / 0.35f));
        drawPolygon(target, {{x - 20, 500}, {x + W + 20, 440}, {x + W + 20, 670}, {x - 20, 730}}, RED);
        drawPolygon(target, {{x - 20, 730}, {x + W + 20, 670}, {x + W + 20, 682}, {x - 20, 742}}, GOLD);
        drawLabel(target, font, "ПОЕХАЛИ!", 130, x + W / 2, 495, CREAM, 0.5);
        drawLabel(target, font, "LET'S GO!", 26, x + W / 2, 655, CREAM, 0.5);
    }
}

enum class IntroKey { None, Next, Skip };

inline IntroKey readIntroKey(RenderWindow &window)
{
    IntroKey key = IntroKey::None;
    Event event;
    while (window.pollEvent(event))
    {
        if (event.type == Event::Closed)
            window.close();
        if (event.type == Event::KeyPressed && event.key.code == Keyboard::Return)
            key = IntroKey::Next;
        if (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape)
            key = IntroKey::Skip;
    }
    return window.isOpen() ? key : IntroKey::Skip;
}

// false: gracz pominal intro
inline bool playStory(RenderWindow &window, const Font &font, Sounds &sounds, const Film &film)
{
    const StoryArt art;
    for (const Plate &plate : STORY)
    {
        const String text = utf8(plate.russian);
        size_t typed = 0;
        int shot = -1; // -1: czerwona plansza
        bool finished = false;
        Clock clock;
        sounds.hit.play();

        while (true)
        {
            float now = clock.getElapsedTime().asSeconds(), t = now - CARD_TIME;
            IntroKey key = readIntroKey(window);
            if (key == IntroKey::Skip)
                return false;
            if (t > SCENE_TIME || (key == IntroKey::Next && (finished || typed == text.getSize())))
                break;
            if (key == IntroKey::Next)
                finished = true;

            window.clear(INK);
            if (t < 0)
                drawCard(window, font, plate.heading, now);
            else
            {
                int current = (t >= plate.cuts[0]) + (t >= plate.cuts[1]);
                if (current != shot)
                    (current == 1 ? sounds.*plate.reveal : sounds.hit).play();
                shot = current;

                size_t letters = finished ? text.getSize() : min<size_t>(text.getSize(), t * 26);
                if (letters / 2 != typed / 2)
                    sounds.key.play();
                typed = letters;

                plate.draw(window, art, shot, shot ? t - plate.cuts[shot - 1] : t, SCENE_TIME - t);
                drawCaption(window, font, plate, text.substring(0, typed));
            }
            film.draw(window, now);
            window.display();
        }
    }
    return true;
}

inline void playCountdown(RenderWindow &window, const Font &font, Sounds &sounds, const Film &film)
{
    const Poster orbit("orbit.jpg"), rocket("rocket.png");
    Clock clock;
    int shown = -1;
    while (true)
    {
        float t = clock.getElapsedTime().asSeconds();
        if (t > 4.8f || readIntroKey(window) != IntroKey::None)
            break;
        if (int(t) != shown && int(t) <= 3)
        {
            shown = int(t);
            (shown < 3 ? sounds.count : sounds.launch).play();
        }
        window.clear(INK);
        drawCountdown(window, font, orbit, rocket, t);
        film.draw(window, t);
        window.display();
    }
}
