#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <cmath>

const int WIDTH = 800;
const int HEIGHT = 600;

// Utility: random float in range
float randf(float min, float max) {
    return min + static_cast<float>(rand()) / RAND_MAX * (max - min);
}

// 🌌 Gradient background
void drawGradient(sf::RenderWindow& window) {
    sf::VertexArray sky(sf::Quads, 4);
    sky[0].position = {0, 0};
    sky[1].position = {WIDTH, 0};
    sky[2].position = {WIDTH, HEIGHT};
    sky[3].position = {0, HEIGHT};
    sky[0].color = sf::Color(5, 5, 40);   // dark blue top
    sky[1].color = sf::Color(5, 5, 40);
    sky[2].color = sf::Color(20, 10, 50); // deep purple bottom
    sky[3].color = sf::Color(20, 10, 50);
    window.draw(sky);
}

// 🌙 Glowing moon
void drawMoon(sf::RenderWindow& window) {
    sf::CircleShape glow(100);
    glow.setFillColor(sf::Color(255, 255, 200, 50));
    glow.setPosition(550, 20);
    window.draw(glow);

    sf::CircleShape moon(50);
    moon.setFillColor(sf::Color(250, 250, 210));
    moon.setPosition(600, 70);
    window.draw(moon);
}

// ✨ Stars
void drawStars(sf::RenderWindow& window, int n, float t) {
    for (int i = 0; i < n; i++) {
        float x = rand() % WIDTH;
        float y = rand() % 400;
        float brightness = 180 + 75 * std::sin(t * 2 + i);
        sf::CircleShape star(1 + rand() % 2);
        star.setFillColor(sf::Color(brightness, brightness, brightness));
        star.setPosition(x, y);
        window.draw(star);
    }
}

// 🪑 Bench
void drawBench(sf::RenderWindow& window) {
    sf::RectangleShape seat(sf::Vector2f(200, 15));
    seat.setFillColor(sf::Color(139, 69, 19));
    seat.setPosition(250, 400);
    window.draw(seat);

    sf::RectangleShape back(sf::Vector2f(200, 10));
    back.setFillColor(sf::Color(160, 82, 45));
    back.setPosition(250, 385);
    window.draw(back);

    for (int i = 0; i < 3; i++) {
        sf::RectangleShape leg(sf::Vector2f(10, 40));
        leg.setFillColor(sf::Color(100, 50, 20));
        leg.setPosition(260 + i * 80, 415);
        window.draw(leg);
    }
}

// 👧 Girl
void drawGirl(sf::RenderWindow& window, float yOffset, bool blink) {
    // Head
    sf::CircleShape head(15);
    head.setFillColor(sf::Color(255, 224, 189));
    head.setPosition(290, 340 + yOffset);
    window.draw(head);

    // Hair
    sf::CircleShape hair(17);
    hair.setFillColor(sf::Color(139, 69, 19));
    hair.setPosition(288, 338 + yOffset);
    window.draw(hair);

    // Eyes (blink)
    if (!blink) {
        sf::CircleShape leftEye(2);
        leftEye.setFillColor(sf::Color::Black);
        leftEye.setPosition(298, 350 + yOffset);
        window.draw(leftEye);

        sf::CircleShape rightEye(2);
        rightEye.setFillColor(sf::Color::Black);
        rightEye.setPosition(305, 350 + yOffset);
        window.draw(rightEye);
    } else {
        sf::RectangleShape blinkLine(sf::Vector2f(8, 1));
        blinkLine.setFillColor(sf::Color::Black);
        blinkLine.setPosition(298, 352 + yOffset);
        window.draw(blinkLine);
    }

    // Body
    sf::RectangleShape body(sf::Vector2f(20, 40));
    body.setFillColor(sf::Color(255, 105, 180));
    body.setPosition(295, 360 + yOffset);
    window.draw(body);

    // Legs
    sf::RectangleShape leftLeg(sf::Vector2f(5, 20));
    leftLeg.setFillColor(sf::Color(70, 70, 70));
    leftLeg.setPosition(298, 400 + yOffset);
    window.draw(leftLeg);

    sf::RectangleShape rightLeg(sf::Vector2f(5, 20));
    rightLeg.setFillColor(sf::Color(70, 70, 70));
    rightLeg.setPosition(307, 400 + yOffset);
    window.draw(rightLeg);
}

// 👦 Boy
void drawBoy(sf::RenderWindow& window, float yOffset) {
    // Head
    sf::CircleShape head(15);
    head.setFillColor(sf::Color(255, 224, 189));
    head.setPosition(350, 340 + yOffset);
    window.draw(head);

    // Hair
    sf::RectangleShape hair(sf::Vector2f(30, 10));
    hair.setFillColor(sf::Color::Black);
    hair.setPosition(350, 340 + yOffset);
    window.draw(hair);

    // Body
    sf::RectangleShape body(sf::Vector2f(20, 40));
    body.setFillColor(sf::Color(100, 149, 237));
    body.setPosition(355, 360 + yOffset);
    window.draw(body);

    // Legs
    sf::RectangleShape leftLeg(sf::Vector2f(5, 20));
    leftLeg.setFillColor(sf::Color(70, 70, 70));
    leftLeg.setPosition(358, 400 + yOffset);
    window.draw(leftLeg);

    sf::RectangleShape rightLeg(sf::Vector2f(5, 20));
    rightLeg.setFillColor(sf::Color(70, 70, 70));
    rightLeg.setPosition(367, 400 + yOffset);
    window.draw(rightLeg);

    // Arm pointing up
    sf::ConvexShape arm;
    arm.setPointCount(3);
    arm.setPoint(0, sf::Vector2f(360, 370 + yOffset));
    arm.setPoint(1, sf::Vector2f(390, 330 + yOffset));
    arm.setPoint(2, sf::Vector2f(365, 375 + yOffset));
    arm.setFillColor(sf::Color(255, 224, 189));
    window.draw(arm);
}

int main() {
    srand(static_cast<unsigned>(time(0)));
    sf::RenderWindow window(sf::VideoMode(WIDTH, HEIGHT), "Starry Night - Couple Scene");

    sf::Clock clock;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        float t = clock.getElapsedTime().asSeconds();

        // Gentle up–down motion (“breathing”)
        float girlOffset = std::sin(t * 2) * 2.0f;
        float boyOffset  = std::sin(t * 2 + 1.0f) * 2.0f;

        // Blink every ~3 seconds
        bool blink = (static_cast<int>(t * 2) % 6 == 0);

        window.clear();

        drawGradient(window);
        drawMoon(window);
        drawStars(window, 150, t);
        drawBench(window);
        drawGirl(window, girlOffset, blink);
        drawBoy(window, boyOffset);

        window.display();
    }

    return 0;
}
