#include "game.hpp"
#include <iostream>
#include<fstream>
Game::Game()
{
    music=LoadMusicStream("Sounds/music.ogg");
    explosionSound=LoadSound("Sounds/explosion.ogg");
    PlayMusicStream(music);
    InitGame();
}
Game::~Game()
{
    Alien::UnloadImages();
    UnloadMusicStream(music);
}

void Game::Update()
{
    if (run)
    {

        double currentime = GetTime();
        if (currentime - timelastspawn > mysteryshipspawninterval)
        {
            mysteryship.Spawn();
            timelastspawn = GetTime();
            mysteryshipspawninterval = GetRandomValue(10, 20);
        }
        for (auto &laser : spaceship.lasers)
        {
            laser.Update();
        }
        MoveAliens();
        Alienshootlaser();
        for (auto &laser : alienLasers)
        {
            laser.Update();
        }
        DeleteInactiveLasers();
        mysteryship.Update();
        checkForCollisions();
    }
    else{
        if(IsKeyDown(KEY_ENTER)){
            Reset();
            InitGame();
        }
    }
}
void Game::Draw()
{
    spaceship.Draw();

    for (auto &laser : spaceship.lasers)
    {
        laser.Draw();
    }
    for (auto &obstacles : obstacles)
    {
        obstacles.Draw();
    }
    for (auto &alien : aliens)
    {
        alien.Draw();
    }
    for (auto &laser : alienLasers)
    {
        laser.Draw();
    }
    mysteryship.Draw();
}

void Game::HandleInput()
{
    if (run)
    {
        if (IsKeyDown(KEY_LEFT))
        {
            spaceship.MoveLeft();
        }
        else if (IsKeyDown(KEY_RIGHT))
        {
            spaceship.MoveRight();
        }
        else if (IsKeyPressed(KEY_SPACE))
        {
            spaceship.FireLaser();
        }
    }
}

void Game::DeleteInactiveLasers()
{
    for (auto it = spaceship.lasers.begin(); it != spaceship.lasers.end();)
    {
        if (!it->active)
        {
            it = spaceship.lasers.erase(it);
        }
        else
        {
            ++it;
        }
    }
    for (auto it = alienLasers.begin(); it != alienLasers.end();)
    {
        if (!it->active)
        {
            it = alienLasers.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

std::vector<Obstacle> Game::CreateObstacles()
{
    int obstacleWidth = Obstacle::grid[0].size() * 3;
    float gap = (GetScreenWidth() - (4 * obstacleWidth)) / 5;

    for (int i = 0; i < 4; i++)
    {
        float offsetx = (i + 1) * gap + i * obstacleWidth;
        obstacles.push_back(Obstacle({offsetx, float(GetScreenHeight() - 200)}));
    }
    return obstacles;
}

std::vector<Alien> Game::CreateAliens()
{
    std::vector<Alien> aliens;
    for (int row = 0; row < 5; row++)
    {
        for (int column = 0; column < 11; column++)
        {
            int alienType;
            if (row == 0)
            {
                alienType = 3;
            }
            else if (row == 1 || row == 2)
            {
                alienType = 2;
            }
            else
            {
                alienType = 1;
            }
            float x = 75 + column * 55;
            float y = 110 + row * 55;
            aliens.push_back(Alien(alienType, {x, y}));
        }
    }
    return aliens;
}
void Game::MoveAliens()
{
    for (auto &alien : aliens)
    {
        if (alien.position.x + alien.alienImages[alien.type - 1].width > GetScreenWidth()-25)
        {
            aliensdirection = -1;
            Movedownaliens(4);
        }
        if (alien.position.x < 25)
        {
            aliensdirection = 1;
            Movedownaliens(4);
        }

        alien.Update(aliensdirection);
    }
}

void Game::Movedownaliens(int distance)
{
    for (auto &alien : aliens)
    {
        alien.position.y += distance;
    }
}

void Game::Alienshootlaser()
{
    double currenttime = GetTime();
    if (currenttime - timelastalienfired >= alienshootlaserinterval && !aliens.empty())
    {

        int randomindex = GetRandomValue(0, aliens.size() - 1);
        Alien &alien = aliens[randomindex];
        alienLasers.push_back(Laser({alien.position.x + alien.alienImages[alien.type - 1].width / 2, alien.position.y + alien.alienImages[alien.type - 1].height}, 6));
        timelastalienfired = GetTime();
    }
}

void Game::checkForCollisions()
{
    // spaceship lasers
    for (auto &laser : spaceship.lasers)
    {
        auto it = aliens.begin();
        while (it != aliens.end())
        {
            if (CheckCollisionRecs(it->getRect(), laser.getRect()))
            {
                PlaySound(explosionSound);

                if(it->type==1){
                    score+=100;
                }else if(it->type==2){
                    score+=200;
                }else if(it->type==3){
                    score+=300;
                }
                checkforhighscore();
                it = aliens.erase(it);
                laser.active = false;
            }
            else
            {
                ++it;
            }
        }
        for (auto &obstacle : obstacles)
        {
            auto it = obstacle.blocks.begin();
            while (it != obstacle.blocks.end())
            {
                if (CheckCollisionRecs(it->getRect(), laser.getRect()))
                {
                    it = obstacle.blocks.erase(it);
                    laser.active = false;
                }
                else
                {
                    ++it;
                }
            }
        }
        if (CheckCollisionRecs(mysteryship.getRect(), laser.getRect()))
        {
            mysteryship.alive = false;
            laser.active = false;
            score+=500;
            checkforhighscore();
            PlaySound(explosionSound);
        }
    }
    // alien lasers
    for (auto &laser : alienLasers)
    {
        if (CheckCollisionRecs(laser.getRect(), spaceship.getRect()))
        {
            laser.active = false;
            lives--;
            if (lives == 0)
            {
                GameOver();
            }
        }
        for (auto &obstacle : obstacles)
        {
            auto it = obstacle.blocks.begin();
            while (it != obstacle.blocks.end())
            {
                if (CheckCollisionRecs(it->getRect(), laser.getRect()))
                {
                    it = obstacle.blocks.erase(it);
                    laser.active = false;
                }
                else
                {
                    ++it;
                }
            }
        }
    }
    // alien collision with obstacle
    for (auto &alien : aliens)
    {
        for (auto &obstacle : obstacles)
        {
            auto it = obstacle.blocks.begin();
            while (it != obstacle.blocks.end())
            {
                if (CheckCollisionRecs(it->getRect(), alien.getRect()))
                {
                    it = obstacle.blocks.erase(it);
                }
                else
                {
                    it++;
                }
            }
        }
        if (CheckCollisionRecs(alien.getRect(), spaceship.getRect()))
        {
            GameOver();
        }
    }
}

void Game::GameOver()
{
    run = false;
}

void Game::InitGame()
{
    obstacles = CreateObstacles();
    aliens = CreateAliens();
    aliensdirection = 1;
    timelastalienfired = 0.0;
    timelastspawn = 0.0;
    lives = 3;
    score=0;
    highscore=loadhighscorefromfile();
    run = true;
    mysteryshipspawninterval = GetRandomValue(10, 20);
}

void Game::checkforhighscore()
{
    if(score>highscore){
        highscore=score;
        savehighscoretofile(highscore);
    }
}

void Game::savehighscoretofile(int highscore)
{
    std::ofstream highscorefile("highscore.txt");
    if(highscorefile.is_open()){
        highscorefile<<highscore;
        highscorefile.close();
    }
    else{
        std::cerr<<"failed to save high score to file"<<std::endl;
    }

}
int  Game::loadhighscorefromfile(){
    int loadhighscore=0;
    std::ifstream highscoreFile("highscore.txt");
    if(highscoreFile.is_open()){
        highscoreFile>>loadhighscore;
        highscoreFile.close();
    }
    else{
        std::cerr<<"failed to load high score from file"<<std::endl;
    }
    return loadhighscore;
}

void Game::Reset(){
    spaceship.Reset();
    aliens.clear();
    alienLasers.clear();
    obstacles.clear();
}
