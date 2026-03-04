#pragma once
#include"spaceship.hpp"
#include"obstacle.hpp"
#include"alien.hpp"
#include"mysteryship.hpp"

class Game{
    public:
        Game();
        ~Game();
        void Draw();
        void Update();
        void HandleInput();
        bool run;
        int lives;
        int score;
        int highscore;
        Music music;
    private:
        void DeleteInactiveLasers();
        std::vector<Obstacle> CreateObstacles();
        std::vector<Alien> CreateAliens();
        void MoveAliens();
        void Movedownaliens(int distance);
        void Alienshootlaser();
        void checkForCollisions();
        void GameOver();
        void Reset();
        void InitGame();
        void checkforhighscore();
        void savehighscoretofile(int highscore);
        int loadhighscorefromfile();
        Spaceship spaceship;
        std::vector<Obstacle>obstacles;
        std::vector<Alien> aliens;
        int aliensdirection;
        std::vector<Laser>alienLasers;
        constexpr static float alienshootlaserinterval=0.35;
        float timelastalienfired;
        Mysteryship mysteryship;
        float mysteryshipspawninterval;
        float timelastspawn;
        Sound explosionSound;
        
};