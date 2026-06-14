
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <fstream>

using namespace sf;
using namespace std;

// BIRD CLASS
class Bird {
private:
    Sprite m_Sprite;
    Texture m_Texture;

    float m_Velocity;
    float m_Gravity;
    float m_JumpStrength;

public:
    Bird(float x, float y) {
        m_Texture.loadFromFile("Graphics/Bird.png");
        m_Sprite.setTexture(m_Texture);
        m_Sprite.setScale(0.2f, 0.2f);
        FloatRect bounds = m_Sprite.getLocalBounds();
        m_Sprite.setOrigin(bounds.width / 2, bounds.height / 2);

        m_Sprite.setPosition(x, y);

        m_Velocity = 0.f;
        m_Gravity = 700.f;
        m_JumpStrength = -300.f;
    }

    void flap() {
        m_Velocity = m_JumpStrength;
        
    }

    void update(Time dt) {

        float deltaTime = dt.asSeconds();

        m_Velocity += m_Gravity * deltaTime;

        m_Sprite.move(0, m_Velocity * deltaTime);

        // Rotation
        float angle = m_Velocity * 0.05f;

        if (angle < -30.f)
            angle = -30.f;

        if (angle > 90.f)
            angle = 90.f;

        m_Sprite.setRotation(angle);
    }

    void draw(RenderWindow& window) {
        window.draw(m_Sprite);
    }

    FloatRect getBounds() {
        return m_Sprite.getGlobalBounds();
    }

    Vector2f getPosition() {
        return m_Sprite.getPosition();
    }

    void reset() {
        m_Sprite.setPosition(200.f, 225.f);
        m_Velocity = 0.f;
        m_Sprite.setRotation(0.f);
    }
};

// PIPE CLASS
class Pipe {
private:
    Sprite m_TopPipe;
    Sprite m_BottomPipe;

    float m_Speed;
    bool m_Passed;

public:
    Pipe(const Texture& texture, float startX, float gapY, float gapSize) {

        float pipeHeight = static_cast<float>(texture.getSize().y);

        float gapTop = gapY - gapSize / 2.f;
        float gapBottom = gapY + gapSize / 2.f;

        // Top pipe, image already inverted/top pipe
        m_TopPipe.setTexture(texture);
        m_TopPipe.setOrigin(0.f, pipeHeight);
        m_TopPipe.setScale(1.f, 1.f);
        m_TopPipe.setPosition(startX, gapTop);

        // Bottom pipe, flip the same image
        m_BottomPipe.setTexture(texture);
        m_BottomPipe.setOrigin(0.f, pipeHeight);
        m_BottomPipe.setScale(1.f, -1.f);
        m_BottomPipe.setPosition(startX, gapBottom);

        m_Speed = 200.f;
        m_Passed = false;
    }

    void update(Time dt) {
        float deltaTime = dt.asSeconds();

        m_TopPipe.move(-m_Speed * deltaTime, 0);
        m_BottomPipe.move(-m_Speed * deltaTime, 0);
    }

    void draw(RenderWindow& window) {
        window.draw(m_TopPipe);
        window.draw(m_BottomPipe);
    }

    bool isOffScreen() {
        return m_TopPipe.getPosition().x < -100;
    }

    FloatRect getTopBounds() {
        return m_TopPipe.getGlobalBounds();
    }

    FloatRect getBottomBounds() {
        return m_BottomPipe.getGlobalBounds();
    }

    bool checkPassed(float birdX) {
        if (!m_Passed && m_TopPipe.getPosition().x < birdX) {
            m_Passed = true;
            return true;
        }

        return false;
    }
};

// MAIN
int main() {

    srand(time(0));

    RenderWindow window(
        VideoMode(1280, 720),
        "Flappy Bird"
    );

    window.setFramerateLimit(120);
    // SOUNDS

Texture pipeTexture;

if (!pipeTexture.loadFromFile("Graphics/Pipes.png")) {
    cout << "Error loading pipe texture\n";
}
    SoundBuffer wingBuffer;
    SoundBuffer hitBuffer;
    SoundBuffer pointBuffer;

    if (!wingBuffer.loadFromFile("Audio/wing.wav")) {
        cout << "Error loading wing sound\n";
    }

    if (!hitBuffer.loadFromFile("Audio/hit.wav")) {
        cout << "Error loading hit sound\n";
    }

    if (!pointBuffer.loadFromFile("Audio/point.wav")) {
        cout << "Error loading point sound\n";
    }

    Sound wingSound;
    Sound hitSound;
    Sound pointSound;

    wingSound.setBuffer(wingBuffer);
    hitSound.setBuffer(hitBuffer);
    pointSound.setBuffer(pointBuffer);
    
    // VIEW

    View view(FloatRect(0, 0, 800, 450));
    view.setViewport(FloatRect(0.f, 0.f, 1.f, 1.f));

    // BACKGROUND
    Texture bgTexture;

    if (!bgTexture.loadFromFile("Graphics/background.jpg")) {
        cout << "Error loading background\n";
    }

    Sprite bg1;
    Sprite bg2;

    bg1.setTexture(bgTexture);
    bg2.setTexture(bgTexture);

    bg1.setScale(
        800.f / bgTexture.getSize().x,
        450.f / bgTexture.getSize().y
    );

    bg2.setScale(
        800.f / bgTexture.getSize().x,
        450.f / bgTexture.getSize().y
    );

    bg1.setPosition(0, 0);
    bg2.setPosition(bg1.getGlobalBounds().width, 0);

    float bgSpeed = 50.f;

    // FLOOR

    RectangleShape floor(Vector2f(800.f, 40.f));
    floor.setFillColor(Color(222, 184, 135));
    floor.setPosition(0, 410.f);


    // BIRD

    Bird bird(200.f, 225.f);

    // PIPES

    vector<Pipe> pipes;

    Clock spawnClock;


    // FONT

    Font font;

    if (!font.loadFromFile("font/flappy.ttf")) {
        cout << "Error loading font\n";
    }

    // Score Text
    Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(30);
    scoreText.setFillColor(Color::Black);
    scoreText.setPosition(20.f, 20.f);

    // High Score Text
    Text highScoreText;
    highScoreText.setFont(font);
    highScoreText.setCharacterSize(24);
    highScoreText.setFillColor(Color::Black);
    highScoreText.setPosition(20.f, 60.f);

    // Start Text
Text startText;
startText.setFont(font);
startText.setCharacterSize(38);
startText.setFillColor(Color::Yellow);

startText.setString(
    "PRESS ENTER TO START\n\n"
    "SPACE  - Jump\n"
    "R      - Restart\n"
    "ESC    - Quit"
);

startText.setPosition(180.f, 140.f);

    // Game Over Text
    Text gameOverText;
    gameOverText.setFont(font);
    gameOverText.setCharacterSize(50);
    gameOverText.setFillColor(Color::Red);
    gameOverText.setString("GAME OVER");
    gameOverText.setPosition(250.f, 150.f);

    // Restart Text
    Text restartText;
    restartText.setFont(font);
    restartText.setCharacterSize(30);
    restartText.setFillColor(Color::Yellow);
    restartText.setString("PRESS R TO RESTART");
    restartText.setPosition(230.f, 230.f);


    // SCORE

    int score = 0;
    int highScore = 0;

    // Load high score
    ifstream inFile("highscore.txt");

    if (inFile.is_open()) {
        inFile >> highScore;
        inFile.close();
    }

   
    // GAME STATE
    
    bool gameStarted = false;
    bool gameOver = false;

   
    // CLOCK
   
    Clock clock;

   
    // GAME LOOP
    
    while (window.isOpen()) {

        Time dt = clock.restart();


//Event


        Event event;

        while (window.pollEvent(event)) {

            if (event.type == Event::Closed)
                window.close();
	    //Escape
	    if (event.type==Event::KeyPressed && event.key.code == Keyboard::Escape){
	    	window.close();
	    }
	    
	    
            // START GAME
            if (
                event.type == Event::KeyPressed &&
                event.key.code == Keyboard::Enter
            ) {
                gameStarted = true;
            }

            // FLAP
            if (
                event.type == Event::KeyPressed &&
                event.key.code == Keyboard::Space &&
                !gameOver && gameStarted
            ) {
                bird.flap();
		wingSound.play();
            }

            // RESTART
            if (
                event.type == Event::KeyPressed &&
                event.key.code == Keyboard::R &&
                gameOver
            ) {
                gameOver = false;
                score = 0;

                pipes.clear();

                bird.reset();
            }
        }

        
        if (gameStarted && !gameOver) {

            // Bird
            bird.update(dt);

            // Background scroll
            float deltaTime = dt.asSeconds();

            bg1.move(-bgSpeed * deltaTime, 0);
            bg2.move(-bgSpeed * deltaTime, 0);

            if (bg1.getPosition().x + bg1.getGlobalBounds().width < 0) {
                bg1.setPosition(
                    bg2.getPosition().x + bg2.getGlobalBounds().width,
                    0
                );
            }

            if (bg2.getPosition().x + bg2.getGlobalBounds().width < 0) {
                bg2.setPosition(
                    bg1.getPosition().x + bg1.getGlobalBounds().width,
                    0
                );
            }

            // Spawn Pipes
           // Spawn Pipes
if (spawnClock.getElapsedTime().asSeconds() > 2.f) {

    float randomY = 150 + rand() % 150;

    pipes.emplace_back(pipeTexture, 900.f, randomY, 120.f);

    spawnClock.restart();
}

            // Update Pipes
            for (int i = 0; i < pipes.size(); i++) {

                pipes[i].update(dt);

                // Collision
                if (
                    bird.getBounds().intersects(
                        pipes[i].getTopBounds()
                    ) ||

                    bird.getBounds().intersects(
                        pipes[i].getBottomBounds()
                    )
                ) {

                    if (!gameOver) {
                        hitSound.play();
                    }

                    gameOver = true;
                    
                }

                // Score
                if (pipes[i].checkPassed(200.f)) {
                    score++;
                    pointSound.play();
                }

                // Remove off-screen
                if (pipes[i].isOffScreen()) {
                    pipes.erase(pipes.begin() + i);
                    i--;
                }
            }

            // Top and Bottom Collision
            if (
                bird.getPosition().y < 0 ||
                bird.getPosition().y > 400
            ) {
                gameOver = true;
                hitSound.play();
            }

            // High Score
            if (score > highScore) {
                highScore = score;

                ofstream outFile("highscore.txt");

                if (outFile.is_open()) {
                    outFile << highScore;
                    outFile.close();
                }
            }
        }

        // UPDATE TEXT
        stringstream ss;
        ss << "Score: " << score;
        scoreText.setString(ss.str());

        stringstream hs;
        hs << "High Score: " << highScore;
        highScoreText.setString(hs.str());

        // DRAW
        window.clear();
        window.setView(view);
        // Background
        window.draw(bg1);
        window.draw(bg2);
        // Pipes
        for (int i = 0; i < pipes.size(); i++) {
            pipes[i].draw(window);
        }
        // Floor
        window.draw(floor);
        // Bird
        bird.draw(window);
        // Score
        window.draw(scoreText);
        window.draw(highScoreText);
        // Start Screen
        if (!gameStarted) {
            window.draw(startText);
        }
        // Game Over Screen
        if (gameOver) {
            window.draw(gameOverText);
            window.draw(restartText);
        }
        window.display();
    }
    return 0;
}

