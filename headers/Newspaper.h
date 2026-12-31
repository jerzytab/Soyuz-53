#pragma once

// Gazeta «Правда» po wygranej misji: naglowek i artykul zaleza od tego, jak poszlo.
// Strona sklada sie raz do tekstury, a potem wkreca na ekran jak w starej kronice

#include "Stories.h"
#include <algorithm>
#include <sstream>
#include <string>
#include <vector>

using namespace std;
using namespace sf;

// Przebieg misji
struct MissionReport
{
    int mission = 0, commander = 0, score = 0, total = 0; // punkty za misje i razem
    int hull = 100, hits = 0, kills = 0, attempts = 1;
    float seconds = 0;

    // 0: ani jednego trafienia, 1: dobrze, 2: ledwo
    int grade() const { return hits == 0 ? 0 : hull <= 35 || attempts > 2 ? 2 : 1; }
};

struct Translated
{
    const char *russian, *english;
};

struct Issue
{
    const char *date;
    Translated headlines[3], outcome[3]; // wedlug MissionReport::grade
    Translated article, caption;
    struct { const char *title, *russian, *english; } shorts[3];
};

const Translated STAMPS[3] = {{"ОТЛИЧНО!", ""}, {"ХОРОШО!", ""}, {"ЕЛЕ-ЕЛЕ!", ""}};

const Issue ISSUES[] = {
    {"12 НОЯБРЯ 2053 ГОДА",
     {{"ЦАРЬ РАЗБИТ БЕЗ ЕДИНОЙ ЦАРАПИНЫ!", "The Tsar is beaten without a single scratch!"},
      {"ЦАРЬ РАЗБИТ!", "The Tsar is beaten!"},
      {"ТЯЖЁЛЫЙ БОЙ ЗА ЛУНУ!", "A hard battle for the Moon!"}},
     {{"Враг не попал ни разу. Учёные просят экипаж рассказать, как это делается.", "The enemy did not hit even once."},
      {"Корабль получил вмятины, но экипаж бодр и просит чаю.", "The ship is dented, but the crew is in good spirits."},
      {"Корабль держится на честном слове и на синей изоленте.", "The ship is held together by a promise and blue tape."}},
     {"Экипаж «Союза-53» освободил Луну от старого мира. Лунный царь на трёхголовом верблюде повержен, рыцари сложили копья. Но звезда, которая вела царя, ушла в сторону Земли.",
      "The crew freed the Moon from the old world, but the star flew off towards the Earth."},
     {"Лунный царь после боя. Фото с борта «Союза-53».", "The Lunar Tsar after the battle."},
     {{"ПОГОДА", "На Луне ясно, минус 170. Ветра нет и не ожидается.", "The Moon: clear, -170. No wind expected."},
      {"СПОРТ", "Прыжки в длину на Луне: новый рекорд, 41 метр.", "Long jump on the Moon: a new record, 41 m."},
      {"ПИСЬМО В РЕДАКЦИЮ", "«Видел звезду. Она двигалась. Прошу разобраться». Дед Матвей", "\"I saw a star. It moved. Please look into it.\""}}},
    {"13 НОЯБРЯ 2053 ГОДА",
     {{"ТАРЕЛКА СБИТА. НИ ОДНОГО ПОПАДАНИЯ!", "The saucer is down. Not one hit taken!"},
      {"ТАРЕЛКА СБИТА!", "The saucer is down!"},
      {"ЗЕМЛЯ СПАСЕНА ЧУДОМ!", "The Earth is saved by a miracle!"}},
     {{"На корабле ни царапины. Конструкторы требуют повысить экипажу норму.", "Not a scratch on the ship."},
      {"Корпус пострадал, но Земля цела. Обмен признан выгодным.", "The hull suffered, but the Earth is whole. A fair trade."},
      {"От корабля осталось немного. Экипаж говорит, что лишнее только мешало.", "Little is left of the ship. The crew did not need the rest."}},
     {"Корабль пришельцев, впервые замеченный над Москвой в 1953 году, вернулся и получил отпор. Тарелка горит на орбите. Однако наши приборы слышат внутри неё стук, похожий на удары сердца.",
      "The ship of 1953 came back and was beaten. But something is still knocking inside."},
     {"Тарелка горит над планетой. Фото спутника.", "The saucer burns above the planet."},
     {{"ПОГОДА", "Над Москвой местами обломки тарелки. Захватите зонт.", "Moscow: scattered saucer debris. Take an umbrella."},
      {"ОБЪЯВЛЕНИЕ", "Колхоз «Заря» примет в дар летающую тарелку под силос.", "Farm will accept a flying saucer to store silage."},
      {"ПИСЬМО В РЕДАКЦИЮ", "«Упало в огород. Дымится. Чьё?» Дед Матвей", "\"It fell into my garden. It smokes. Whose is it?\""}}},
    {"14 НОЯБРЯ 2053 ГОДА",
     {{"ЗВЕЗДА ПОГАСЛА. ЭКИПАЖ НЕУЯЗВИМ!", "The star is out. The crew is invincible!"},
      {"ЗВЕЗДА ПОГАСЛА!", "The star is out!"},
      {"ПОСЛЕДНИЙ УДАР РЕШИЛ ВСЁ!", "The last blow decided everything!"}},
     {{"Враг не попал ни разу. Музей просит корабль, пока он новый.", "The enemy never hit. The museum wants the ship while it is new."},
      {"Корабль потрёпан, но идёт домой своим ходом.", "The ship is battered, but it is flying home by itself."},
      {"Экипаж вёл бой на одном двигателе и на одном упрямстве.", "The crew fought on one engine and pure stubbornness."}},
     {"Сердце звезды остановлено. Машина из пяти двигателей, сто лет пугавшая Землю, разбита внутри собственного корабля. Вифлеемской звезды больше нет. Война окончена. Готовьте салют!",
      "The heart of the star has stopped. The war is over. Prepare the salute!"},
     {"Всё, что осталось от сердца звезды.", "All that is left of the heart of the star."},
     {{"ПОГОДА", "Ночи станут немного темнее: одной звездой меньше.", "Nights will be a bit darker: one star less."},
      {"СЕГОДНЯ", "Салют во всех городах. Вход свободный.", "Salute in every city. Free entry."},
      {"ПИСЬМО В РЕДАКЦИЮ", "«Спасибо. Сплю спокойно». Дед Матвей", "\"Thank you. I sleep well now.\""}}},
};

const Color PAPER(236, 225, 198), PRINT(34, 28, 28);

// Druk: czcionka z gry jest pochyla, wiec skos ja prostuje, a narrow zweza jak w gazecie
class Press
{
    RenderTarget &target;
    const Font &font;
    static constexpr int SHARP = 2; // litery rysowane w skali strony, nie powiekszane

    public:
    Press(RenderTarget &target, const Font &font) : target(target), font(font) {}

    float width(const String &text, int size, float narrow) const
    {
        Text line(text, font, size * SHARP);
        line.setStyle(Text::Bold);
        return line.getLocalBounds().width * narrow / SHARP;
    }

    void word(const String &text, int size, float x, float y, float narrow, Color color, float align = 0, bool heavy = false) const
    {
        Text drawn(text, font, size * SHARP);
        drawn.setStyle(Text::Bold);
        drawn.setFillColor(color);
        drawn.setOutlineColor(color);
        drawn.setOutlineThickness(heavy ? size * SHARP / 34.f : 0);
        const FloatRect box = drawn.getLocalBounds();
        const float upright = 0.21f;
        Transform place;
        place.translate(x - box.width * narrow / SHARP * align, y);
        place.scale(narrow / SHARP, 1.f / SHARP);
        place.combine(Transform(1, upright, -box.left - upright * size * SHARP * 0.9f, 0, 1, 0, 0, 0, 1));
        target.draw(drawn, place);
    }

    void line(const string &text, int size, float x, float y, float narrow, Color color, float align = 0, bool heavy = false) const
    {
        word(utf8(text), size, x, y, narrow, color, align, heavy);
    }

    // Naglowek rozciagniety na podana szerokosc, ale nie grubszy niz widest
    void headline(const string &text, int size, float x, float y, float room, float widest, Color color) const
    {
        const float narrow = min(widest, room / width(utf8(text), size, 1));
        line(text, size, x + room / 2, y, narrow, color, 0.5f, true);
    }

    // Wyjustowany akapit; zwraca y pod ostatnim wierszem
    float column(const string &text, int size, float x, float y, float room, float step, Color color, bool justified = true) const
    {
        const float narrow = 0.86f, space = size * 0.27f;
        vector<String> words;
        istringstream stream(text);
        for (string word; stream >> word;)
            words.push_back(utf8(word));
        for (size_t first = 0; first < words.size();)
        {
            float sum = 0;
            size_t last = first;
            for (; last < words.size(); last++)
            {
                const float next = width(words[last], size, narrow);
                if (last > first && sum + next + space * (last - first) > room)
                    break;
                sum += next;
            }
            const float gap = justified && last < words.size() && last - first > 1 ? (room - sum) / (last - first - 1) : space;
            for (float at = x; first < last; first++)
            {
                word(words[first], size, at, y, narrow, color);
                at += width(words[first], size, narrow) + gap;
            }
            y += step;
        }
        return y;
    }

    void box(float x, float y, float w, float h, Color color) const
    {
        drawPolygon(target, {{x, y}, {x + w, y}, {x + w, y + h}, {x, y + h}}, color);
    }
};

// Serce zgaslo: silniki leza na podlodze statku
inline void drawDeadHeart(RenderTarget &target, const BoardArt &art, float t)
{
    Camera camera(target, W / 2, H / 2 + 118, 1.05f, t, 0);
    drawShip(target, art, 90, 500);
    const float x = W / 2;
    drawGlow(target, x, 560, 420, Color(120, 60, 25));
    drawSmoke(target, art.smoke, x + 90, 560, t);
    const float places[5][3] = {{-330, 668, 12}, {-170, 640, 205}, {330, 672, -8}, {190, 640, 160}, {30, 676, 176}};
    for (auto &place : places)
        art.motor.drawMiddle(target, x + place[0], place[1], 0.85f, place[2]);
    art.core.drawMiddle(target, x - 20, 588, 0.42f, 40);
    drawFire(target, art.fire, x - 250, 690, 52, t);
    drawFire(target, art.fire, x + 110, 690, 62, t + 2);
}

// Zdjecie prasowe: scena z gry w szarosciach i rastrze drukarskim
inline Texture takePhoto(const StoryArt &art, int mission, float aspect)
{
    RenderTexture scene;
    const float zoom = 1.5f;
    scene.create(W * zoom, H * zoom, SMOOTH_EDGES);
    scene.setView(View(FloatRect(0, 0, W, H)));
    float middle = W / 2;
    if (mission == 0)
    {
        drawTsarBeaten(scene, art, 0, 1.6f, 0);
        middle = W * 0.44f;
    }
    else if (mission == 1)
    {
        drawSaucerHit(scene, art, 0, 1.4f, 0);
        middle = W * 0.55f;
    }
    else
        drawDeadHeart(scene, art.board, 4);
    scene.display();

    const Image image = scene.getTexture().copyToImage();
    const float wide = min(W, (BAND - 16) * aspect), left = max(0.f, min(W - wide, middle - wide / 2));
    Image print;
    print.create(wide * zoom, (BAND - 16) * zoom);
    for (unsigned y = 0; y < print.getSize().y; y++)
        for (unsigned x = 0; x < print.getSize().x; x++)
        {
            const Color c = image.getPixel(min<unsigned>(image.getSize().x - 1, x + left * zoom), y + 8 * zoom);
            const float light = pow((c.r * 0.22f + c.g * 0.58f + c.b * 0.2f) / 255, 0.85f) * 1.08f;
            const float dots = (cos((x + y) * 0.95f) + cos((x * 1.f - y) * 0.95f)) * 0.17f; // raster pod katem 45 stopni
            const float ink = 1 - max(0.f, min(1.f, (light + dots - 0.5f) * 1.7f + 0.5f));
            print.setPixel(x, y, Color(PAPER.r + (PRINT.r - PAPER.r) * ink, PAPER.g + (PRINT.g - PAPER.g) * ink, PAPER.b + (PRINT.b - PAPER.b) * ink));
        }
    Texture photo;
    photo.loadFromImage(print);
    photo.setSmooth(true);
    photo.generateMipmap();
    return photo;
}

const float PAGE_WIDTH = 1080, PAGE_HEIGHT = 760;

inline void drawPage(RenderTarget &target, const Font &font, const Texture &photo, const CommanderArt &commanders, const MissionReport &report)
{
    const Issue &issue = ISSUES[report.mission];
    const Press press(target, font);
    const int grade = report.grade();
    const float left = 28, right = PAGE_WIDTH - 28, room = right - left;
    target.clear(PAPER);

    // Winieta
    press.line("ПРОЛЕТАРИИ ВСЕХ СТРАН, СОЕДИНЯЙТЕСЬ!", 13, left, 14, 0.9f, PRINT);
    press.line("ПРАВДА", 106, left, 16, 0.93f, PRINT, 0, true);
    commanders.drawFace(target, report.commander, 596, 24, 82);
    press.line(string("КОМАНДИР ") + COMMANDERS[report.commander].name, 11, 637, 118, 0.85f, RED, 0.5f);
    press.box(706, 20, right - 706, 104, PRINT);
    press.box(709, 23, right - 709 - 3, 98, PAPER);
    const float side = (706 + right) / 2;
    press.line("№ " + to_string(318 + report.mission) + " (49" + to_string(417 + report.mission) + ")", 19, side, 28, 0.9f, PRINT, 0.5f);
    press.line(issue.date, 21, side, 54, 0.9f, RED, 0.5f);
    press.line("ЦЕНА 3 КОП.", 17, side, 88, 0.9f, PRINT, 0.5f);
    press.box(left, 142, room, 4, PRINT);
    press.box(left, 149, room, 1.5f, PRINT);

    const Translated &headline = issue.headlines[grade];
    press.headline(headline.russian, 78, left, 146, room, 1.05f, RED);
    press.line(headline.english, 17, PAGE_WIDTH / 2, 240, 0.95f, PRINT, 0.5f);
    press.box(left, 268, room, 1.5f, PRINT);

    // Zdjecie z podpisem
    const float photoWidth = 580, photoHeight = 316;
    Sprite picture(photo);
    picture.setPosition(left, 280);
    picture.setScale(photoWidth / photo.getSize().x, photoHeight / photo.getSize().y);
    target.draw(picture);
    press.line(issue.caption.russian, 15, left, 600, 0.88f, PRINT);
    press.line(issue.caption.english, 12, left, 620, 0.92f, DARK_RED);

    // Artykul
    const float x = left + photoWidth + 20, wide = right - x;
    float y = press.column(string(issue.article.russian) + " " + issue.outcome[grade].russian, 18, x, 274, wide, 23, PRINT);
    y = press.column(string(issue.article.english) + " " + issue.outcome[grade].english, 13, x, y + 4, wide, 16.5f, DARK_RED, false);

    // Wynik misji
    const float top = 506, bottom = 640;
    press.box(x, top, wide, bottom - top, PRINT);
    press.line("ОЧКИ ЗА МИССИЮ", 14, x + 14, top + 9, 0.9f, SAND);
    press.line(to_string(report.score), 50, x + 14, top + 24, 0.95f, GOLD, 0, true);
    press.line("ВСЕГО: " + to_string(report.total), 17, x + 14, top + 98, 0.9f, CREAM);
    const int minutes = report.seconds / 60, rest = int(report.seconds) % 60;
    const pair<const char *, string> rows[] = {
        {"КОРПУС", to_string(report.hull) + "%"}, {"ПОПАДАНИЙ", to_string(report.hits)}, {"СБИТО", to_string(report.kills)},
        {"ВРЕМЯ", to_string(minutes) + (rest < 10 ? ":0" : ":") + to_string(rest)}, {"ПОПЫТКА", to_string(report.attempts)}};
    for (int i = 0; i < 5; i++)
    {
        const float row = top + 9 + i * 23.5f;
        press.line(rows[i].first, 15, x + 226, row, 0.9f, SAND);
        press.line(rows[i].second, 17, right - 14, row - 2, 0.9f, CREAM, 1);
    }

    // Drobne wiadomosci
    press.box(left, 650, room, 1.5f, PRINT);
    const float gap = 22, cell = (room - 2 * gap) / 3;
    for (int i = 0; i < 3; i++)
    {
        const float at = left + i * (cell + gap);
        if (i > 0)
            press.box(at - gap / 2, 658, 1.5f, 90, PRINT);
        press.line(issue.shorts[i].title, 15, at, 655, 0.95f, RED);
        const float under = press.column(issue.shorts[i].russian, 15, at, 676, cell, 19, PRINT, false);
        press.column(issue.shorts[i].english, 13, at, under + 2, cell, 16, DARK_RED, false);
    }

    // Zagiecie na pol i przybrudzone brzegi
    const Color crease(60, 40, 20, 46), none(60, 40, 20, 0);
    for (int way : {-1, 1})
    {
        const float middle = PAGE_WIDTH / 2, reach = middle + way * 26;
        VertexArray fold(Quads);
        for (auto &edge : {make_pair(Vector2f(middle, 0), crease), make_pair(Vector2f(reach, 0), none),
                           make_pair(Vector2f(reach, PAGE_HEIGHT), none), make_pair(Vector2f(middle, PAGE_HEIGHT), crease)})
            fold.append(Vertex(edge.first, edge.second));
        target.draw(fold);
    }
}

// Czerwona pieczatka z ocena
inline void drawStamp(RenderTarget &target, const Font &font, const string &text, float x, float y, float t)
{
    const View normal = target.getView();
    View view = normal;
    const float slam = 1 + 2.2f * (1 - easeOut(t / 0.14f));
    view.setCenter(Vector2f(x, y) + (normal.getCenter() - Vector2f(x, y)) / slam);
    view.setSize(normal.getSize() / slam);
    target.setView(view);
    RectangleShape frame(Vector2f(312, 82));
    frame.setOrigin(156, 41);
    frame.setPosition(x, y);
    frame.setRotation(-9);
    frame.setFillColor(Color(PAPER.r, PAPER.g, PAPER.b, 225));
    frame.setOutlineThickness(7);
    frame.setOutlineColor(RED);
    target.draw(frame);
    Text word(utf8(text), font, 50);
    word.setStyle(Text::Bold);
    word.setFillColor(RED);
    word.setOutlineColor(RED);
    word.setOutlineThickness(1.6f);
    const FloatRect box = word.getLocalBounds();
    word.setOrigin(box.left + box.width / 2, box.top + box.height / 2);
    word.setPosition(x, y);
    word.setRotation(-9);
    target.draw(word);
    target.setView(normal);
}

const float PAPER_LANDS = 0.75f, STAMP_FALLS = 1.5f, PAPER_TIME = 40;

inline void drawNewspaper(RenderTarget &target, const Font &font, const Texture &page, int grade, float t)
{
    const float landed = min(1.f, t / PAPER_LANDS), size = 0.03f + 0.97f * landed * landed;
    const float thud = max(0.f, 1 - fabs(t - PAPER_LANDS - 0.08f) / 0.12f) + max(0.f, 1 - fabs(t - STAMP_FALLS - 0.16f) / 0.12f);
    Camera camera(target, W / 2, H / 2, 1.02f + 0.008f * thud, t, 6 * thud);
    target.clear(DARK_RED);
    drawRays(target, W / 2, H / 2, 24, Color(108, 10, 14), t * 5);

    const float fit = min(712 / PAGE_HEIGHT, (W - 90) / PAGE_WIDTH), y = 372;
    auto sheet = [&](float shift, float drop, float angle, Color color)
    {
        RectangleShape paper(Vector2f(PAGE_WIDTH, PAGE_HEIGHT));
        paper.setOrigin(PAGE_WIDTH / 2, PAGE_HEIGHT / 2);
        paper.setPosition(W / 2 + shift, y + drop);
        paper.setScale(fit * size, fit * size);
        paper.setRotation(angle + 720 * (1 - landed));
        paper.setFillColor(color);
        target.draw(paper);
    };
    if (landed == 1) // egzemplarze pod spodem
    {
        sheet(10, 12, 3.4f, Color(60, 6, 8));
        sheet(-6, 4, 2.6f, Color(196, 182, 152));
        sheet(4, 2, -3.2f, Color(214, 200, 170));
    }
    sheet(9, 11, -1, Color(40, 4, 6, 150));
    Sprite front(page);
    front.setOrigin(page.getSize().x / 2.f, page.getSize().y / 2.f);
    front.setScale(PAGE_WIDTH / page.getSize().x * fit * size, PAGE_HEIGHT / page.getSize().y * fit * size);
    front.setPosition(W / 2, y);
    front.setRotation(-1 + 720 * (1 - landed));
    target.draw(front);

    if (t > STAMP_FALLS)
        drawStamp(target, font, STAMPS[grade].russian, W / 2 - 130 * fit, y + 124 * fit, t - STAMP_FALLS);
    if (t > STAMP_FALLS + 0.5f)
        drawLabel(target, font, "ENTER - ДАЛЕЕ", 18, W / 2, 762, CREAM, 0.5);
}

inline Texture printPage(const Font &font, const BoardArt &board, const MissionReport &report)
{
    const StoryArt art{board};
    const Texture photo = takePhoto(art, report.mission, 580.f / 316);
    RenderTexture page;
    page.create(PAGE_WIDTH * 2, PAGE_HEIGHT * 2, SMOOTH_EDGES);
    page.setView(View(FloatRect(0, 0, PAGE_WIDTH, PAGE_HEIGHT)));
    drawPage(page, font, photo, board.commanders, report);
    page.display();
    Texture print = page.getTexture();
    print.setSmooth(true);
    print.generateMipmap();
    return print;
}

inline void showNewspaper(RenderWindow &window, const Font &font, Sounds &sounds, const Film &film, const BoardArt &board, const MissionReport &report)
{
    const Texture page = printPage(font, board, report);
    Clock clock;
    int thuds = 0;
    while (true)
    {
        const float t = clock.getElapsedTime().asSeconds();
        // Enter wcisniety jeszcze w walce nie zamyka gazety, zanim wyladuje
        if ((readIntroKey(window) != IntroKey::None && t > PAPER_LANDS + 0.3f) || t > PAPER_TIME || !window.isOpen())
            break;
        if (thuds < (t > PAPER_LANDS) + (t > STAMP_FALLS + 0.1f))
        {
            thuds++;
            sounds.hit.play();
        }
        window.clear(INK);
        drawNewspaper(window, font, page, report.grade(), t);
        film.draw(window, t);
        sounds.music.update();
        window.display();
    }
}
