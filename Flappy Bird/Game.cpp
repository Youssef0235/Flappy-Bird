#include <iostream>
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <fstream> 

using namespace std;
using namespace sf;

#define SPEED -5 // Speed of pipes and grounds
#define Sover -10 // Transition for game over
#define GAP 165 // gap between pipes
#define DIS 1330 // distances between pipes
// 1330


enum GameState
{
    MainMenu,
    eTTP,
    eGame,
    eDifficulty,
    Credits,
    eThemes,
    BirdThemes,
    GameOver
};

GameState currentGameState = GameState::MainMenu;

RenderWindow window(VideoMode(1700, 800), "Flappy Bird", Style::Default);
Event event;
const float SCREEN_W = window.getSize().x;
const float SCREEN_H = window.getSize().y;

short int diff = 0, BirdTheme = 0, ChooseTheme = 0, dashDo = 0, scoreCounterForAbility = 0, dashGap = 1;
bool ttp = 0, Reseting = 0, press = 0, th = 0, dashColl = 0;
float Velocity, Gravity, PipeSpeedUpNDown = 0.75;

// FOR DASH
Clock dashTimer2;

Font MainFont;
Font FontTheme;
Font fontrate;
// DIFF 4      ----> PLEASE DO NOT EDIT HERE <----
Clock piTimer;
bool boolPI[5];
Music newLevelMusic;
bool musicPlayed;


bool shieldOn;


void setFonts()
{
    FontTheme.loadFromFile("arial.TTF");
    fontrate.loadFromFile("pixelmix_bold.ttf");
    MainFont.loadFromFile("pixelmix.ttf");
}
void setAssets();
void transition(); 
void draw();
void AnimateCredits();


struct Flash
{
    RectangleShape TheFlash;
    Clock Flash_dt;
    bool FlashOn, RestartTime;

    void Constructor()
    {
        TheFlash.setSize(Vector2f(window.getSize().x, window.getSize().y));
        FlashOn = 0, RestartTime = 0;
    }

    void Draw()
    {
        if (!RestartTime)
        {
            Flash_dt.restart();
            RestartTime = 1;
        }

        if (FlashOn && Flash_dt.getElapsedTime().asSeconds() < 0.15)
            TheFlash.setFillColor(Color(0, 0, 0, 150));

        else
            TheFlash.setFillColor(Color(0, 0, 0, 0));

        window.draw(TheFlash);
    }
} Flash;

struct Pipes
{
    Sprite PiUp[6];
    Sprite PiDown[6];
    Texture Tex[10];

    int Rand;
    bool x, y, a, b;

    void Constructor()
    {
        Tex[0].loadFromFile("GreenPipeUp.png");
        Tex[1].loadFromFile("GreenPipeDown.png");
        Tex[2].loadFromFile("WhitePipeUp.png");
        Tex[3].loadFromFile("WhitePipeDown.png");
        Tex[4].loadFromFile("YellowPipeUp.png");
        Tex[5].loadFromFile("YellowPipeDown.png");
        Tex[6].loadFromFile("BluePipeUp.png");
        Tex[7].loadFromFile("BluePipeDown.png");
        Tex[8].loadFromFile("map1pipeup.png");
        Tex[9].loadFromFile("map1pipedown.png");

        for (int i = 0; i < 5; i++)
        {
            GenRan();
            if (ChooseTheme == 0)
            {
                PiUp[i].setTexture(Tex[0]);
                PiDown[i].setTexture(Tex[1]);
            }

            if (ChooseTheme == 2)
            {
                PiUp[i].setTexture(Tex[2]);
                PiDown[i].setTexture(Tex[3]);
            }

            if (ChooseTheme == 1)
            {
                PiUp[i].setTexture(Tex[4]);
                PiDown[i].setTexture(Tex[5]);
            }

            if (ChooseTheme == 3)
            {
                PiUp[i].setTexture(Tex[6]);
                PiDown[i].setTexture(Tex[7]);
            }
            if (ChooseTheme == 4)
            {
                PiUp[i].setTexture(Tex[8]);
                PiDown[i].setTexture(Tex[9]);
            }
            
            PiUp[i].setPosition(1700, Rand);
            PiDown[i].setPosition(1700, (PiUp[i].getPosition().y - GAP * 5) + 20);
        }
        x = 0, y = 0, a = 0, b = 0;
    }

    void GenRan()
    {
        Rand = 260 + rand() % 236;
    }
    // 1600
    // 180
    void MovePipes()
    {
        PiUp[0].move(SPEED, 0);
        PiDown[0].move(SPEED, 0);

        if (PiUp[0].getPosition().x <= DIS)
            x = 1;
        if (x == 1)
        {
            PiUp[1].move(SPEED, 0);
            PiDown[1].move(SPEED, 0);
        }

        if (PiUp[1].getPosition().x <= DIS)
            y = 1;
        if (y == 1)
        {
            PiUp[2].move(SPEED, 0);
            PiDown[2].move(SPEED, 0);
        }

        if (PiUp[2].getPosition().x <= DIS)
            a = 1;
        if (a == 1)
        {
            PiUp[3].move(SPEED, 0);
            PiDown[3].move(SPEED, 0);
        }

        if (PiUp[3].getPosition().x <= DIS)
            b = 1;
        if (b == 1)
        {
            PiUp[4].move(SPEED, 0);
            PiDown[4].move(SPEED, 0);
        }


       
    }

    void ResetPipesPosition()
    {
        for (int i = 0; i < 5; i++)
        {
            GenRan();
            if (PiUp[i].getPosition().x <= -135)
            {
                PiUp[i].setPosition(1700, Rand);
                PiDown[i].setPosition(1700, (PiUp[i].getPosition().y - GAP * 5) + 20);
                boolPI[i] = false;
            }
        }
    }

    void Draw()
    {
        for (int i = 0; i < 5; i++)
        {
            window.draw(PiUp[i]);
            window.draw(PiDown[i]);
        }
    }
} Pipes;
// pipes2 IS ONLY USED AT DIFF 4
struct pipes2
{
    Sprite PiUp[3]; Sprite PiDown[3]; Sprite invisPIPE; Texture Tex[10];
    bool moved[3]; bool movedd[3];
    bool incresed[3];
    int Gap = 640; int hh = -115;
    Clock stTimer;
    int spcy = 400;


    float spd = 29.5;
    float pipeSpd = -7;
    void set() {
        Tex[0].loadFromFile("GreenPipeUp.png");
        Tex[1].loadFromFile("GreenPipeDown.png");
        Tex[2].loadFromFile("WhitePipeUp.png");
        Tex[3].loadFromFile("WhitePipeDown.png");
        Tex[4].loadFromFile("YellowPipeUp.png");
        Tex[5].loadFromFile("YellowPipeDown.png");
        Tex[6].loadFromFile("BluePipeUp.png");
        Tex[7].loadFromFile("BluePipeDown.png");
        Tex[8].loadFromFile("map1pipeup.png");
        Tex[9].loadFromFile("map1pipedown.png");
        invisPIPE.setTexture(Tex[8]);
        invisPIPE.setScale(0.2, 1);
        invisPIPE.setPosition(175,100);
        incresed[0] = false;
        incresed[1] = false;
        incresed[2] = false;
        for (int i = 0; i < 3; i++)
            moved[i] = false;
        for (int i = 0; i < 3; i++)
            movedd[i] = false;
        for (int i = 0; i < 3; i++)
        {
            if (ChooseTheme == 0)
            {
                PiUp[i].setTexture(Tex[0]);
                PiDown[i].setTexture(Tex[1]);
            }

            if (ChooseTheme == 2)
            {
                PiUp[i].setTexture(Tex[2]);
                PiDown[i].setTexture(Tex[3]);
            }

            if (ChooseTheme == 1)
            {
                PiUp[i].setTexture(Tex[4]);
                PiDown[i].setTexture(Tex[5]);
            }

            if (ChooseTheme == 3)
            {
                PiUp[i].setTexture(Tex[6]);
                PiDown[i].setTexture(Tex[7]);
            }
            if (ChooseTheme == 4)
            {
                PiUp[i].setTexture(Tex[8]);
                PiDown[i].setTexture(Tex[9]);
            }

            PiUp[i].setPosition(1700 + Gap * i, spcy);
            PiDown[i].setPosition(1700 + Gap * i, (PiUp[i].getPosition().y - GAP * 5) + 20);
            
        }
    }
    void movePipes() {

        for (int i = 0; i < 3; i++) {
            PiUp[i].move(pipeSpd, 0);
            PiDown[i].move(pipeSpd, 0);

            if (PiUp[i].getPosition().x <= hh) {
                PiUp[i].setPosition(1700, spcy);
                PiDown[i].setPosition(1700, (PiUp[i].getPosition().y - GAP*5)+20);
                moved[i] = false;
                movedd[i] = false;
            }
            if (PiUp[i].getPosition().x < 570 && PiUp[i].getPosition().x>530) {
                int upORdown = rand() % 2;
                if (upORdown && !moved[i]) {
                    PiUp[i].move(0, spd);
                    PiDown[i].move(0, spd);
                    moved[i] = false;
                    movedd[i] = true;
                }
                else  if (!movedd[i]) {
                    PiUp[i].move(0, -spd);
                    PiDown[i].move(0, -spd);
                    movedd[i] = false;
                    moved[i] = true;
                }
            }
        }
        


    }
    void draw() {
        for (int i = 0; i < 3; i++) {
            window.draw(PiUp[i]);
            window.draw(PiDown[i]);
        }
        
    }    

}pp; // PLEASE DO NOT EDIT HERE

struct Ground
{
    Sprite TwoGrounds;
    Texture Grounds[5];
    void Constructor(int PosX, int PosY)
    {
        Grounds[0].loadFromFile("ClassicLand.PNG");
        Grounds[1].loadFromFile("ShanghaiLand.PNG");
        Grounds[2].loadFromFile("TokyoLand.PNG");
        Grounds[3].loadFromFile("LondonLand.PNG");
        Grounds[4].loadFromFile("map1land.jpg");

        if (ChooseTheme == 0)
            TwoGrounds.setTexture(Grounds[0]);

        else if (ChooseTheme == 1)
            TwoGrounds.setTexture(Grounds[1]);

        else if (ChooseTheme == 2)
            TwoGrounds.setTexture(Grounds[2]);

        else if (ChooseTheme == 3)
            TwoGrounds.setTexture(Grounds[3]);
        else if (ChooseTheme == 4)
            TwoGrounds.setTexture(Grounds[4]);
        TwoGrounds.setPosition(PosX, PosY);
        TwoGrounds.setScale(2.18, 1);
    }

    void MoveGrounds()
    {
        if (diff == 4)
            TwoGrounds.move(-7, 0);
        else
            TwoGrounds.move(SPEED, 0);

        if (TwoGrounds.getPosition().x <= -1700)
            TwoGrounds.setPosition(1700, 700);
    }

    void Draw()
    {
        window.draw(TwoGrounds);
    }

} Lone, Ltwo;

struct Bird
{
    Texture TxOne[4], TxTwo[4], TxThree[4];
    Texture TxOneB[4], TxTwoB[4], TxThreeB[4];
    Sprite Bird;
    Clock dt, UpAndDown;
    SoundBuffer H, J, W;
    Sound Hit, Jump, Whoop;
    int Rotation, Iterator;
    bool Input, Splayed, ToMove;

    void Constructor(float Scale, float PosX, float PosY)
    {
        TxOne[0].loadFromFile("birddown.png");
        TxOne[1].loadFromFile("birdmid.png");
        TxOne[2].loadFromFile("birdup.png");
        TxOne[3].loadFromFile("birdmid.png");

        TxOneB[0].loadFromFile("birddownb.png");
        TxOneB[1].loadFromFile("birdmidb.png");
        TxOneB[2].loadFromFile("birdupb.png");
        TxOneB[3].loadFromFile("birdmidb.png");

        TxTwo[0].loadFromFile("birddown2.png");
        TxTwo[1].loadFromFile("birdmid2.png");
        TxTwo[2].loadFromFile("birdup2.png");
        TxTwo[3].loadFromFile("birdmid2.png");

        TxTwoB[0].loadFromFile("birddown2b.png");
        TxTwoB[1].loadFromFile("birdmid2b.png");
        TxTwoB[2].loadFromFile("birdup2b.png");
        TxTwoB[3].loadFromFile("birdmid2b.png");

        TxThree[0].loadFromFile("birddown3.png");
        TxThree[1].loadFromFile("birdmid3.png");
        TxThree[2].loadFromFile("birdup3.png");
        TxThree[3].loadFromFile("birdmid3.png");
        
        TxThreeB[0].loadFromFile("birddown3b.png");
        TxThreeB[1].loadFromFile("birdmid3b.png");
        TxThreeB[2].loadFromFile("birdup3b.png");
        TxThreeB[3].loadFromFile("birdmid3b.png");


        Bird.setPosition(PosX, PosY);
        Bird.setOrigin((Bird.getGlobalBounds().width / 2) - 2, Bird.getGlobalBounds().height / 2);
        Bird.setScale(Scale, Scale);
        Bird.setRotation(0);

        J.loadFromFile("Jump.wav");
        Jump.setBuffer(J);

        H.loadFromFile("Hit.wav");
        Hit.setBuffer(H);

        W.loadFromFile("Whoop.wav");
        Whoop.setBuffer(W);

        Splayed = 0, Velocity = 0, ToMove = 0, Rotation = 0, Iterator = 0, Input = 0, Gravity = 0.35;
    }

    void Animate()
    {
        if (dt.getElapsedTime().asSeconds() > 0.06)
        {
            if (Iterator < 3)
                Iterator++;

            else
                Iterator = 0;

            if (BirdTheme == 0)
            {
                if (shieldOn)
                    Bird.setTexture(TxOneB[Iterator]);
                else
                    Bird.setTexture(TxOne[Iterator]);
            }

            if (BirdTheme == 1) 
            {
                if(shieldOn)
                    Bird.setTexture(TxTwoB[Iterator]);
                else
                    Bird.setTexture(TxTwo[Iterator]);
            }
        
            if (BirdTheme == 2) 
            {
                if(shieldOn)
                    Bird.setTexture(TxThreeB[Iterator]);
                else
                    Bird.setTexture(TxThree[Iterator]);
            }

            dt.restart();
        }
    }

    void UpNDown()
    {
        if (UpAndDown.getElapsedTime().asSeconds() >= 0.1 && !ToMove)
        {
            Bird.move(0, -1);
            ToMove = 1;
        }
        if (UpAndDown.getElapsedTime().asSeconds() >= 0.2 && ToMove)
        {
            Bird.move(0, 1);
            ToMove = 0;
            UpAndDown.restart();
        }
    }

    void RotateDown()
    {
        if (Rotation <= 35)
            Rotation += 3;

        Bird.setRotation(Rotation);
    }

    void RotateUp()
    {
        if (Rotation >= -35)
            Rotation = -35;

        Bird.setRotation(Rotation);
    }

    void GUI()
    {
        Bird.move(0, Velocity);
        if (!Input && event.type == Event::KeyPressed)
        {
            if (event.key.code == Keyboard::Space)
            {
                Jump.play();
                Input = 1;

                if (diff == 1)
                    Velocity = 5;

                else
                    Velocity = -5;

                Bird.move(0, Velocity * 9 / 5);
            }
        }

        if (event.type == Event::KeyReleased)
        {
            if (event.key.code == Keyboard::Space)
                Input = 0;
        }
    }

    void MoveDTCol()
    {
        if (!(Bird.getGlobalBounds().intersects(Lone.TwoGrounds.getGlobalBounds()) || Bird.getGlobalBounds().intersects(Ltwo.TwoGrounds.getGlobalBounds())))
        {
            Bird.setRotation(75);
            Bird.move(0, 7);
        }
    }

    void Draw()
    {
        window.draw(Bird);
    }
} Bird;

struct Scoring
{
    Font ScoreFont;
    Text Score, HighScore;
    SoundBuffer ScoInc;
    Sound ScoreSound;
    int Sinc, EasyHigh = 0, MediumHigh = 0, HardHigh = 0, level4High =7;
    bool MoveScoreUp;

    void Constructor(int x, int y, int size)
    {
        ScoreFont.loadFromFile("JANDAMANATEESOLID.ttf");
        Score.setFont(ScoreFont);
        Score.setCharacterSize(size);
        Score.setPosition(x, y); // 280, 100
        Score.setString(to_string(Sinc));

        HighScore.setFont(ScoreFont);

        HighScore.setPosition(950, 1195);
        HighScore.setCharacterSize(20);

        ScoInc.loadFromFile("Score.wav");
        ScoreSound.setBuffer(ScoInc);

        MoveScoreUp = 0, Sinc = 0;
    }

    void hsSetup()
    {
        ifstream EasyHighScore("EasyHighScore.txt");
        ifstream MediumHighScore("MediumHighScore.txt");
        ifstream HardHighScore("HardHighScore.txt");

        if (diff == 0)
        {
            HighScore.setString(to_string(EasyHigh));

            if (EasyHighScore.is_open())
            {
                EasyHighScore >> EasyHigh;
                EasyHighScore.close();
            }

            if (Sinc > EasyHigh)
                EasyHigh = Sinc;

            ofstream highScoreFile("EasyHighScore.txt");
            if (highScoreFile.is_open())
            {
                highScoreFile << EasyHigh;
                highScoreFile.close();
            }
        }

        if (diff == 1)
        {
            HighScore.setString(to_string(MediumHigh));

            if (MediumHighScore.is_open())
            {
                MediumHighScore >> MediumHigh;
                MediumHighScore.close();
            }

            if (Sinc > MediumHigh)
                MediumHigh = Sinc;

            ofstream highScoreFile("MediumHighScore.txt");
            if (highScoreFile.is_open())
            {
                highScoreFile << MediumHigh;
                highScoreFile.close();
            }
        }

        if (diff == 2)
        {
            HighScore.setString(to_string(HardHigh));

            if (HardHighScore.is_open())
            {
                HardHighScore >> HardHigh;
                HardHighScore.close();
            }

            if (Sinc > HardHigh)
                HardHigh = Sinc;

            ofstream highScoreFile("HardHighScore.txt");
            if (highScoreFile.is_open())
            {
                highScoreFile << HardHigh;
                highScoreFile.close();
            }
        }
        if(diff ==4)
        {
            HighScore.setString(to_string(level4High));
            if (Sinc > level4High)
                level4High = Sinc;
        }
    }

    void IncScore()
    {
        if ((Bird.Bird.getPosition().x == Pipes.PiUp[0].getPosition().x || Bird.Bird.getPosition().x == Pipes.PiUp[1].getPosition().x || Bird.Bird.getPosition().x == Pipes.PiUp[2].getPosition().x) || Bird.Bird.getPosition().x == Pipes.PiUp[3].getPosition().x || Bird.Bird.getPosition().x == Pipes.PiUp[4].getPosition().x)
        {
            ScoreSound.play();
            Sinc++;
            Score.setString(to_string(Sinc));
            scoreCounterForAbility++;
        }
        if (diff == 4) {
            if (pp.invisPIPE.getGlobalBounds().intersects(pp.PiUp[0].getGlobalBounds()) && !pp.incresed[0]) {
                ScoreSound.play();
                Sinc++;
                Score.setString(to_string(Sinc));
                //scoreCounterForAbility++;
                pp.incresed[0] = true;
            }
            if (!(pp.invisPIPE.getGlobalBounds().intersects(pp.PiUp[0].getGlobalBounds()))) {
                pp.incresed[0] = false;
            }

            if (pp.invisPIPE.getGlobalBounds().intersects(pp.PiUp[1].getGlobalBounds()) && !pp.incresed[1]) {
                ScoreSound.play();
                Sinc++;
                Score.setString(to_string(Sinc));
               // scoreCounterForAbility++;
                pp.incresed[1] = true;
            }
            if (!(pp.invisPIPE.getGlobalBounds().intersects(pp.PiUp[1].getGlobalBounds()))) {
                pp.incresed[1] = false;
            }

            if (pp.invisPIPE.getGlobalBounds().intersects(pp.PiUp[2].getGlobalBounds()) && !pp.incresed[2]) {
                ScoreSound.play();
                Sinc++;
                Score.setString(to_string(Sinc));
                //scoreCounterForAbility++;
                pp.incresed[2] = true;
            }

            if (!(pp.invisPIPE.getGlobalBounds().intersects(pp.PiUp[2].getGlobalBounds()))) {
                pp.incresed[2] = false;
            }

        }
    }

    void ForGameOver()
    {

        if (!MoveScoreUp)
        {
            Constructor(950, 1135, 20);
            MoveScoreUp = 1;
        }

        if (HighScore.getPosition().y > 370)
            HighScore.move(0, Sover);

        if (Score.getPosition().y > 310)
            Score.move(0, Sover);
    }

    void DrawScore()
    {
        window.draw(Score);
    }

    void DrawHighScore()
    {
        window.draw(HighScore);
    }
} Score;

// CHECK THIS FIRST
struct ShieldBubble
{
    Texture ShieldB;
    Sprite Shield;
    bool canLose;
    bool spawned = false;
    Sound sound; SoundBuffer bf;
    Sound boom; SoundBuffer bff;
    bool SoundPlayed;
    bool BoomPlayed;
    Clock dt;
    bool canRespawn = true;
    bool restartT;
    bool piLeaved = true;
    void Constructor()
    {
        ShieldB.loadFromFile("3.png");
        Shield.setTexture(ShieldB);
        Shield.setPosition(800, 400);
        Shield.setScale(3, 3);
        canLose = 1;
        shieldOn = false;
        spawned = false;
        bf.loadFromFile("bubbles.mp3");
        bff.loadFromFile("boomBubble.mp3");
        sound.setBuffer(bf);
        boom.setBuffer(bff);
        sound.setLoop(true);
        bool SoundPlayed;
        bool BoomPlayed;
        canRespawn = true;
        restartT = true;
         piLeaved = true;
    }
    void Pos() {
        Vector2f pos;
        pos = Pipes.PiUp[0].getPosition();
        Shield.setPosition(pos.x , pos.y -100 );
    }

    void Conditions()
    {
        //Shield.move(-5, 0);
        if (Pipes.PiUp[0].getPosition().x <= -135 and canRespawn )
            piLeaved = true;
        if (Bird.Bird.getGlobalBounds().intersects(Shield.getGlobalBounds()) and canRespawn)
        {
            canRespawn = false;
            //Shield.setScale(0, 0);
            canLose = 0;
            shieldOn = true;
            if (!SoundPlayed) {
                sound.play();
                SoundPlayed = true;
            }
        }
        
    }

    void Draw()
    {   
        if (restartT)
            dt.restart();
        if(!shieldOn and canRespawn and piLeaved)
            window.draw(Shield);
        if (dt.getElapsedTime().asSeconds() > 4) {
            canRespawn = true;
            restartT = true;
        }
    }
    
}shieldBubble;

// REST OF BUBBLE STUFF HERE WITH PIPES ONLY
struct Collision
{
    bool collided;
    Clock superPower;
    bool restartclock;
    void Constructor()
    {
        restartclock = 0;
    }
    void CollisionWPipes(Sprite pipes[])
    {
        // PLEASE DO NOT EDIT HERE
        if ((Bird.Bird.getGlobalBounds().intersects(pipes[0].getGlobalBounds()) 
            || Bird.Bird.getGlobalBounds().intersects(pipes[1].getGlobalBounds()) 
            || Bird.Bird.getGlobalBounds().intersects(pipes[2].getGlobalBounds()) 
            || Bird.Bird.getGlobalBounds().intersects(pipes[3].getGlobalBounds()) 
            || Bird.Bird.getGlobalBounds().intersects(pipes[4].getGlobalBounds()))
            ||Bird.Bird.getGlobalBounds().intersects(pp.PiUp[0].getGlobalBounds()) 
            || Bird.Bird.getGlobalBounds().intersects(pp.PiUp[1].getGlobalBounds())
            || Bird.Bird.getGlobalBounds().intersects(pp.PiUp[2].getGlobalBounds())
            || Bird.Bird.getGlobalBounds().intersects(pp.PiDown[0].getGlobalBounds())
            || Bird.Bird.getGlobalBounds().intersects(pp.PiDown[1].getGlobalBounds())
            || Bird.Bird.getGlobalBounds().intersects(pp.PiDown[2].getGlobalBounds())
            )
        {
            /*if (!Bird.Splayed)
            {
                Bird.Whoop.play();
                Bird.Hit.play();
                Bird.Splayed = 1;
            }
            Bird.Bird.setRotation(75);
            Flash.FlashOn = 1;
            currentGameState = GameState::GameOver;*/
            collided = true;
        }
        // PLEASE DO NOT EDIT HERE
        if (collided) 
        {
            if (shieldBubble.canLose) {
                if (!Bird.Splayed)
                {
                    Bird.Whoop.play();
                    Bird.Hit.play();
                    Bird.Splayed = 1;
                }
                Bird.Bird.setRotation(75);
                Flash.FlashOn = 1;
                currentGameState = GameState::GameOver;
            }
            else if (!shieldBubble.canLose)
            {
                shieldBubble.restartT = false;
                //shieldBubble.piLeaved = false;
                if (!shieldBubble.BoomPlayed) {
                    shieldBubble.sound.stop();
                    shieldBubble.boom.play();
                    shieldBubble.BoomPlayed = true;
                    shieldOn = false;
                }

                if (!restartclock) 
                {
                    superPower.restart();
                    restartclock = true;
                }
                if (float(superPower.getElapsedTime().asSeconds()) >= 0.8) {
                    shieldBubble.canLose = true;
                    shieldOn = false;
                    restartclock = false;
                    collided = false;
                    shieldBubble.BoomPlayed = false;
                    shieldBubble.SoundPlayed = false;
                }
            }
        }

        
    }

    void CollisionWGround()
    {
        if (Bird.Bird.getPosition().y <= 10)
            Bird.Bird.setPosition(Bird.Bird.getPosition().x, 10);

        if (Bird.Bird.getGlobalBounds().intersects(Lone.TwoGrounds.getGlobalBounds()) || Bird.Bird.getGlobalBounds().intersects(Ltwo.TwoGrounds.getGlobalBounds()))
        {
            if (!Bird.Splayed)
            {
                Bird.Hit.play();
                Bird.Splayed = 1;
            }
            currentGameState = GameState::GameOver;
        }
    }
void CollisionMedium()
{

    if (diff == 1 && Bird.Bird.getPosition().y <= 0)
    {
        if (!Bird.Splayed)
        {
            Bird.Hit.play();
            Bird.Splayed = 1;
        }
        currentGameState = GameState::GameOver;
    }
}
}Collide;

struct GameOverMenu
{
    Texture gameOver[4];
    Sprite over[4];
    Sprite medal, nmedal;
    Texture medalTx[4];

    bool GetMedal;

    void Constuctor()
    {
        gameOver[0].loadFromFile("gameover.png");
        gameOver[1].loadFromFile("score.png");
        gameOver[2].loadFromFile("btn-play.png");
        gameOver[3].loadFromFile("Theme.png");

        medalTx[0].loadFromFile("Silver-Medal.png");
        medalTx[1].loadFromFile("Bronze-Medal.png");
        medalTx[2].loadFromFile("Gold-Medal.png");
        medalTx[3].loadFromFile("Platinum-Medal.png");

        medal.setScale(0.55, 0.55);

        GetMedal = 0, th = 0;

        for (int i = 0; i < 4; i++)
        {
            over[i].setTexture(gameOver[i]);  // over 0 = gameover, over 1 = score

            if (i == 1)
                over[i].setScale(1.5, 1.5);

            else
                over[i].setScale(1.4, 1.4);
        }
        over[0].setScale(1.6, 1.6);

        over[0].setPosition(665, 985);
        over[1].setPosition(650, 1075);

        over[2].setPosition(670, 1265);
        over[3].setPosition(845, 1265);
        medal.setPosition(695, 1140);
    }

    void Transition()
    {

        if (over[0].getPosition().y > 160)
            over[0].move(0, Sover);

        if (over[1].getPosition().y > 250)
            over[1].move(0, Sover);

        if (over[2].getPosition().y > 440)
            over[2].move(0, Sover);

        if (over[3].getPosition().y > 440)
            over[3].move(0, Sover);

        if (medal.getPosition().y > 315)
            medal.move(0, Sover);

    }
    void medall()
    {
        if (Score.Sinc > 9)
        {
            medal.setTexture(medalTx[0]);
            GetMedal = true;
        }

        if (Score.Sinc > 19)
            medal.setTexture(medalTx[1]);

        if (Score.Sinc > 29)
            medal.setTexture(medalTx[2]);

        if (Score.Sinc > 39)
            medal.setTexture(medalTx[3]);
    }

    void Draw()
    {
        for (int i = 0; i < 4; i++)
        {
            window.draw(over[i]);
        }
        if (GetMedal)
            window.draw(medal);
    }

    void GameOverGUI()
    {
        if (Mouse::isButtonPressed(Mouse::Left) && currentGameState == GameState::GameOver && !press)
        {

            if (Mouse::getPosition(window).x > 671 && Mouse::getPosition(window).x < 815 && Mouse::getPosition(window).y > 438 && Mouse::getPosition(window).y < 513)
            {
                currentGameState = GameState::eTTP;
                press = true;
            }

            if (Mouse::getPosition(window).x > 845 && Mouse::getPosition(window).x < 988 && Mouse::getPosition(window).y > 438 && Mouse::getPosition(window).y < 513)
            {
                currentGameState = GameState::eThemes;
                th = true;
                press = true;
            }
        }
    }
} Gover;

struct Difficulty
{
    Clock PipeTimer;
    void DifficultySettings()
    {
        if (diff == 0 || diff == 2 || diff ==4)
        {
            Velocity += Gravity;

            if (Velocity >= 0)
                Bird.RotateDown();

            else
                Bird.RotateUp();

            if (diff == 2)
            {
                for (int i = 0; i < 5; i++)
                {
                    if (i % 2 == 0)
                    {
                        Pipes.PiUp[i].move(0, -PipeSpeedUpNDown);
                        Pipes.PiDown[i].move(0, -PipeSpeedUpNDown);
                    }
                    else
                    {
                        Pipes.PiUp[i].move(0, PipeSpeedUpNDown);
                        Pipes.PiDown[i].move(0, PipeSpeedUpNDown);
                    }


                    if ((int)PipeTimer.getElapsedTime().asSeconds() >= 2)
                    {
                        PipeSpeedUpNDown *= -1;
                        PipeTimer.restart();
                    }
                }
            }
            
        }

        if (diff == 1)
        {
            Velocity -= Gravity;
            if (Velocity <= 0)
                Bird.RotateDown();

            else
                Bird.RotateUp();
        }
    }
}Difficulty;

struct Menu
{
    Sprite MainMenuS[6];
    RectangleShape WhiteRectangles[3];
    Texture MainMenuT[4];
    RectangleShape darkWindow;
    Text textrate;
    Vector2u windowSize = window.getSize();
    CircleShape triangle;
    Sprite BirdForButton; // Bird On Button
    Texture birdtheme;

    void set()
    {
        //birdtheme.loadFromFile("birdmid3.png");
        if(BirdTheme == 0)
        BirdForButton.setTexture(Bird.TxOne[1]);

        else if(BirdTheme == 1)
            BirdForButton.setTexture(Bird.TxTwo[1]);

        else
            BirdForButton.setTexture(Bird.TxThree[1]);

        BirdForButton.setScale(1.7, 1.7);
        BirdForButton.setPosition(1150, 570);

        darkWindow.setSize(Vector2f(SCREEN_W, SCREEN_H));
        darkWindow.setFillColor(Color(0, 0, 0, 210));

        MainMenuT[0].loadFromFile("btn-play.png");
        MainMenuT[1].loadFromFile("Theme.png");
        MainMenuT[2].loadFromFile("game_title.png");
        MainMenuT[3].loadFromFile("btn-rate.png");



        MainMenuS[4].setTexture(MainMenuT[0]);
        MainMenuS[4].setPosition(Vector2f(1100, 550));
        MainMenuS[4].setScale(1.5f, 1.5f);


        WhiteRectangles[0].setSize(Vector2f(200.f, 100.f));
        WhiteRectangles[0].setPosition(Vector2f(1120, 560));
        WhiteRectangles[0].setFillColor(Color::White);
        WhiteRectangles[0].setScale(0.5f, 0.65f);

        textrate.setFont(fontrate);
        textrate.setCharacterSize(25);
        textrate.setString("Credits");
        textrate.setFillColor((Color(240, 240, 0, 255)));
        textrate.setPosition(713, 580);

        MainMenuS[3].setTexture(MainMenuT[3]);
        MainMenuS[3].setPosition(Vector2f(700, 550));
        MainMenuS[3].setScale(2.5f, 2.5f);

        WhiteRectangles[1].setSize(Vector2f(95.0f, 35.0f));
        WhiteRectangles[1].setPosition(Vector2f(725, 570));
        WhiteRectangles[1].setOutlineColor(Color::White);
        WhiteRectangles[1].setFillColor(Color::White);


        triangle.setPosition(Vector2f(33.f, 48.f));
        triangle.setRadius(17.f);
        triangle.setPointCount(3);
        triangle.setFillColor(Color::Green);
        triangle.setOutlineThickness(5.f);
        triangle.setRotation(270.f);

        WhiteRectangles[2].setSize(Vector2f(70.0f, 25.0f));
        WhiteRectangles[2].setPosition(Vector2f(20.f, 14.f));
        WhiteRectangles[2].setOutlineColor(Color::White);
        WhiteRectangles[2].setFillColor(Color::White);


        MainMenuS[1].setTexture(MainMenuT[0]);
        MainMenuS[1].setPosition(Vector2f(500, 550));
        MainMenuS[1].setScale(1.5f, 1.5f);

        MainMenuS[5].setTexture(MainMenuT[3]);
        MainMenuS[5].setPosition(Vector2f(5, 5));
        MainMenuS[5].setScale(1.5f, 1.5f);

        MainMenuS[2].setTexture(MainMenuT[1]);
        MainMenuS[2].setPosition(Vector2f(900, 550));
        MainMenuS[2].setScale(1.5f, 1.5f);

        MainMenuS[0].setTexture(MainMenuT[2]);
        MainMenuS[0].setPosition(Vector2f(655, 100));
        MainMenuS[0].setScale(2.0f, 2.0f);

    }

    void draw()
    {
        Bird.UpNDown();
        Bird.Animate();
        Lone.Draw();
        Ltwo.Draw();
        Bird.Draw();
        window.draw(MainMenuS[0]);
        window.draw(MainMenuS[1]);
        window.draw(MainMenuS[2]);
        window.draw(MainMenuS[3]);
        window.draw(WhiteRectangles[1]);
        window.draw(menu.textrate);
        window.draw(MainMenuS[4]);
        window.draw(WhiteRectangles[0]);
        window.draw(BirdForButton);
    }
}menu;

struct Themes
{
    Sprite themes;
    Texture Textures[5];

    void Constructor()
    {
        Textures[0].loadFromFile("Classic.png");
        Textures[1].loadFromFile("Shanghai.jpg");
        Textures[2].loadFromFile("Tokyo.png");
        Textures[3].loadFromFile("London.jpg");
        Textures[4].loadFromFile("Map1.jpg");

        themes.setTexture(Textures[0]);
        themes.setPosition(0, 0);
    }

    void ChoosingThemeGUI()
    {
        if (currentGameState == GameState::eThemes)
        {
            if (Mouse::isButtonPressed(Mouse::Left) && Mouse::getPosition(window).x > 840 && Mouse::getPosition(window).x < 1265 && Mouse::getPosition(window).y > 40 && Mouse::getPosition(window).y < 362 && !press)
            {
                ChooseTheme = 3;
                press = true;
                if (th)
                    currentGameState = GameState::eTTP;
                else
                    currentGameState = GameState::MainMenu;
            }

            if (Mouse::isButtonPressed(Mouse::Left) && Mouse::getPosition(window).x > 840 && Mouse::getPosition(window).x < 1265 && Mouse::getPosition(window).y > 365 && Mouse::getPosition(window).y < 688 && !press)
            {
                ChooseTheme = 2;

                press = true;
                if (th)
                    currentGameState = GameState::eTTP;
                else
                    currentGameState = GameState::MainMenu;
            }

            if (Mouse::isButtonPressed(Mouse::Left) && Mouse::getPosition(window).x > 438 && Mouse::getPosition(window).x < 838 && Mouse::getPosition(window).y > 41 && Mouse::getPosition(window).y < 362 && !press)
            {
                ChooseTheme = 0;
                press = true;
                if (th)
                    currentGameState = GameState::eTTP;
                else
                    currentGameState = GameState::MainMenu;
            }

            if (Mouse::isButtonPressed(Mouse::Left) && Mouse::getPosition(window).x > 438 && Mouse::getPosition(window).x < 838 && Mouse::getPosition(window).y > 365 && Mouse::getPosition(window).y < 688 && !press)
            {
                ChooseTheme = 1;
                press = true;
                if (th)
                    currentGameState = GameState::eTTP;
                else
                    currentGameState = GameState::MainMenu;
            }
            if (diff == 4)
                ChooseTheme = 4;
        }
    }

    void Draw()
    {
        themes.setTexture(Textures[ChooseTheme]);
        window.draw(themes);
    }

    Sprite SpriteTheme1;
    Texture theme1;

    Sprite SpriteTheme2;
    Texture theme2;

    Sprite SpriteTheme3;
    Texture theme3;

    Sprite SpriteTheme4;
    Texture theme4;

    RectangleShape titleBar;
    Text titleText;

    void set()
    {
        Text titleText1("Choose a Theme", FontTheme, 20);
        titleText = titleText1;

        theme1.loadFromFile("Classic.png");
        SpriteTheme1.setTexture(theme1);
        SpriteTheme1.setPosition(Vector2f(440, 40));
        SpriteTheme1.setScale(0.25, 0.41);

        theme2.loadFromFile("London.jpg");
        SpriteTheme2.setTexture(theme2);
        SpriteTheme2.setPosition(Vector2f(840, 40));
        SpriteTheme2.setScale(0.25, 0.41);

        theme3.loadFromFile("Shanghai.jpg");
        SpriteTheme3.setTexture(theme3);
        SpriteTheme3.setPosition(Vector2f(440, 365));
        SpriteTheme3.setScale(0.25, 0.41);

        theme4.loadFromFile("Tokyo.png");
        SpriteTheme4.setTexture(theme4);
        SpriteTheme4.setPosition(Vector2f(840, 365));
        SpriteTheme4.setScale(0.25, 0.41);

        titleBar.setSize(Vector2f(828, 40));
        titleBar.setFillColor(Color::Black);
        titleBar.setOrigin(titleBar.getGlobalBounds().width / 2, titleBar.getOrigin().y);
        titleBar.setPosition(window.getSize().x / 2 + 2, 0);

        titleText.setFillColor(Color::White);
        titleText.setPosition(800, 10); // Adjusted for vertical centering
    }
    void draw()
    {
        Lone.Draw();
        Ltwo.Draw();
        window.draw(menu.darkWindow);
        window.draw(menu.MainMenuS[5]);
        window.draw(menu.WhiteRectangles[2]);
        window.draw(menu.triangle);
        window.draw(SpriteTheme1);
        window.draw(SpriteTheme2);
        window.draw(SpriteTheme3);
        window.draw(SpriteTheme4);
        window.draw(titleBar);
        window.draw(titleText);
    }

} Themes;

struct credits
{
    Font font;
    Text text[7];
    Clock wingTimer;
    short int currBird = 0, Colour = 30;
    RectangleShape black;
    Sprite birds[7];

    void set()
    {
        font.loadFromFile("JANDAMANATEESOLID.ttf");
        black.setSize(Vector2f(SCREEN_W, SCREEN_H));
        black.setFillColor(Color(0, 0, 0, 150));

        for (int i = 0; i < 7; i++)
        {
            text[i].setFont(font);
            text[i].setFillColor(Color(100 + (Colour * i), 10 + (Colour * i), 200 - (Colour * i)));
            text[i].setOrigin(text[i].getGlobalBounds().width / 2, text[i].getGlobalBounds().height / 2);
            text[i].setScale(1.5, 1.5);
        }

        for (int i = 0; i < 7; i++)
        {
            birds[i] = Bird.Bird;
            if (BirdTheme == 0)
                birds[i].setTexture(Bird.TxOne[0]);
            else if (BirdTheme == 1)
                birds[i].setTexture(Bird.TxTwo[0]);
            else
                birds[i].setTexture(Bird.TxThree[0]);

            birds[i].setOrigin(birds[0].getGlobalBounds().width / 2, text[i].getGlobalBounds().height / 2);
            birds[i].setScale(1.3, 1.3);
        }
    }

    void ResetCredits()
    {
        text[0].setString("Youssef Fayek");
        text[1].setString("Maria Akram");
        text[2].setString("Karen Bahaa");
        text[3].setString("Maria Ramy");
        text[4].setString("Karen Ashraf");
        text[5].setString("Jennifer Hany");
        text[6].setString("Omar Zamel");

        birds[0].setPosition(SCREEN_W / 2 - text[0].getGlobalBounds().width / 2 - 3, 910 - 100);
        birds[1].setPosition(SCREEN_W / 2 - text[0].getGlobalBounds().width / 2 - 20, 980 - 100);
        birds[2].setPosition(SCREEN_W / 2 - text[0].getGlobalBounds().width / 2 - 20, 1050 - 100);
        birds[3].setPosition(SCREEN_W / 2 - text[0].getGlobalBounds().width / 2 - 20, 1120 - 100);
        birds[4].setPosition(SCREEN_W / 2 - text[0].getGlobalBounds().width / 2 - 20, 1190 - 100);
        birds[5].setPosition(SCREEN_W / 2 - text[0].getGlobalBounds().width / 2 - 20, 1260 - 100);
        birds[6].setPosition(SCREEN_W / 2 - text[0].getGlobalBounds().width / 2 - 20, 1330 - 100);
        text[0].setPosition(SCREEN_W / 2 - 150, 800);
        text[1].setPosition(SCREEN_W / 2 - 150, 870);
        text[2].setPosition(SCREEN_W / 2 - 150, 940);
        text[3].setPosition(SCREEN_W / 2 - 150, 1010);
        text[4].setPosition(SCREEN_W / 2 - 150, 1080);
        text[5].setPosition(SCREEN_W / 2 - 150, 1150);
        text[6].setPosition(SCREEN_W / 2 - 150, 1220);
    }

    void draw()
    {
        for (int i = 0; i < 7; i++)
        {
            window.draw(text[i]);
            window.draw(birds[i]);
        }
        window.draw(menu.MainMenuS[5]);
        window.draw(menu.WhiteRectangles[2]);
        window.draw(menu.triangle);
    }

    void move()
    {
        if (text[0].getPosition().y >= SCREEN_H / 2 - 240)
        {
            for (int i = 0; i < 7; i++)
            {
                text[i].move(0, -1);
                birds[i].move(0, -1);
            }
        }
    }

    void wingMove()
    {
        if (wingTimer.getElapsedTime().asMilliseconds() >= 150)
        {
            currBird = (currBird + 1) % 3;
            for (int i = 0; i < 7; i++)
            {
                if (BirdTheme == 0)
                    birds[i].setTexture(Bird.TxOne[currBird]);
                else if (BirdTheme == 1)
                    birds[i].setTexture(Bird.TxTwo[currBird]);
                else
                    birds[i].setTexture(Bird.TxThree[currBird]);
            }
            wingTimer.restart();
        }
    }
}credits;

struct levels
{
    RectangleShape Rectangle;
    Texture play;
    Sprite btnplay1;
    RectangleShape rectangle2;
    Texture play2;
    Sprite btnplay2;
    RectangleShape rectangle3;
    Texture play3;
    Sprite btnplay3;

    Text text;
    Text text2;
    Text text3;


    Sprite level4; Texture level4tx;
    bool inLevel4 = false;
    void level4tran() {
        if (diff == 4 and ( currentGameState == GameState::eTTP or currentGameState == GameState::eGame))
        {
            inLevel4 = true;
            if (!musicPlayed) {
                newLevelMusic.play();
                musicPlayed = true;
            }
        }
        else {
            newLevelMusic.stop();
            musicPlayed = false;
        }
        Vector2i mousePos = Mouse::getPosition(window);
        
        if (mousePos.x > 1561 and mousePos.x < 1663 and mousePos.y > 754 and mousePos.y < 796) {
            if (level4.getPosition().y > 695)
                level4.move(0, -3);
        }
        
        else
        {
            if (level4.getPosition().y < 785)
                level4.move(0, 3);
        }

    }

    void set()
    {
        RectangleShape _Rectangle(Vector2f(200, 100));
        RectangleShape _rectangle2(Vector2f(200.f, 100.f));
        RectangleShape _rectangle3(Vector2f(200.f, 100.f));
       
        Rectangle = _Rectangle;
        rectangle3 = _rectangle3;
        rectangle2 = _rectangle2;
        level4tx.loadFromFile("level4icon.png");
        level4.setTexture(level4tx);


        // (1560,700)
        level4.setPosition(1560, 760);
        level4.setScale(0.2, 0.2);


        Rectangle.setPosition(Vector2f(790, 180));
        Rectangle.setFillColor(Color::White);
        Rectangle.setScale(0.7f, 0.7f);

        play.loadFromFile("btn-play.png");
        btnplay1.setTexture(play);
        btnplay1.setPosition(Vector2f(735, 150));
        btnplay1.setScale(2.0f, 2.0f);

        rectangle2.setPosition(Vector2f(790, 330));
        rectangle2.setFillColor(Color::White);
        rectangle2.setScale(0.7f, 0.7f);

        play2.loadFromFile("btn-play.png");
        btnplay2.setTexture(play2);
        btnplay2.setPosition(Vector2f(735, 320));
        btnplay2.setScale(2.0f, 2.0f);

        rectangle3.setPosition(Vector2f(790, 520));
        rectangle3.setFillColor(Color::White);
        rectangle3.setScale(0.7f, 0.7f);

        play3.loadFromFile("btn-play.png");
        btnplay3.setTexture(play3);
        btnplay3.setPosition(Vector2f(735, 490));
        btnplay3.setScale(2.0f, 2.0f);

        text.setFont(MainFont);
        text.setString("Easy");
        text.setCharacterSize(40);
        text.setFillColor(Color::Green);
        text.setPosition(780, 185);

        text2.setFont(MainFont);
        text2.setString("Medium");
        text2.setCharacterSize(40);
        text2.setFillColor(Color(240, 240, 0, 255));

        text2.setPosition(760, 355);

        text3.setFont(MainFont);
        text3.setString("Hard");
        text3.setCharacterSize(40);
        text3.setFillColor(Color::Red);
        text3.setPosition(780, 525);
    }

    void draw()
    {
        window.draw(menu.MainMenuS[5]); // return back button
        Lone.Draw();
        Ltwo.Draw();
        window.draw(menu.WhiteRectangles[2]); // 
        window.draw(menu.triangle);
        window.draw(level.btnplay1);//
        window.draw(level.btnplay2); //
        window.draw(level.btnplay3); // play
        window.draw(level.Rectangle);
        window.draw(level.rectangle2);
        window.draw(level.rectangle3);
        window.draw(level.text); // easy
        window.draw(level.text2); // medium
        window.draw(level.text3); // hard
        window.draw(level4);
    }
}level;

struct TapToPlayMenu
{
    Texture Textures[2]; // Textures[0] = ttp, Textures[1] = get ready
    Sprite Stuff[2]; // Stuff[0] = ttp, Stuff[1] = get ready

    void Constructor()
    {
        Textures[0].loadFromFile("ttplay.png");
        Stuff[0].setTexture(Textures[0]);
        Stuff[0].setPosition(815, 220);

        Textures[1].loadFromFile("getready.png");
        Stuff[1].setTexture(Textures[1]);
        Stuff[1].setPosition(740, 100);
        Stuff[1].setScale(1.3, 1.3);
    }
    void Draw()
    {
        window.draw(Stuff[0]);
        window.draw(Stuff[1]);
        window.draw(menu.MainMenuS[5]);
        window.draw(menu.WhiteRectangles[2]);
        window.draw(menu.triangle);
    }
} Tmenu;

struct BirdThemes
{
    Sprite ForBirdTheme[3]; // 3 Rate Buttons
    RectangleShape ForBirds[3]; // 3 White Rectangles
    Sprite ThreeBirds[3]; // The 3 Birds
    Clock BirdTimer, TinyMove;
    short int Counter;
    bool ToMove;

    void Constructor()
    {
        for (int i = 0; i < 3; i++)
        {
            ForBirdTheme[i].setTexture(menu.MainMenuT[3]);
            ForBirdTheme[i].setOrigin(ForBirdTheme[i].getGlobalBounds().width / 2, ForBirdTheme[i].getOrigin().y);
            ForBirdTheme[i].setScale(2, 2);

            ForBirds[i].setSize(Vector2f(80, 30));
            ForBirds[i].setOrigin(ForBirds[i].getGlobalBounds().width / 2, ForBirds[i].getOrigin().y);

            ThreeBirds[i].setScale(1.5, 1.5);
        }

        ForBirdTheme[0].setPosition(window.getSize().x / (3) - 100, 400);
        ForBirdTheme[1].setPosition(window.getSize().x / (3) + 300, 400);
        ForBirdTheme[2].setPosition(window.getSize().x / (3) + 700, 400);

        ForBirds[0].setPosition(window.getSize().x / (3) - 100, 420);
        ForBirds[1].setPosition(window.getSize().x / (3) + 300, 420);
        ForBirds[2].setPosition(window.getSize().x / (3) + 700, 420);

        ThreeBirds[0].setTexture(Bird.TxOne[0]);
        ThreeBirds[1].setTexture(Bird.TxTwo[0]);
        ThreeBirds[2].setTexture(Bird.TxThree[0]);

        ThreeBirds[0].setPosition(window.getSize().x / (3) - 124, 415);
        ThreeBirds[1].setPosition(window.getSize().x / (3) + 276, 415);
        ThreeBirds[2].setPosition(window.getSize().x / (3) + 676, 415);

        Counter = 0, ToMove = 0;
    }

    void BTanimate()
    {
        if (BirdTimer.getElapsedTime().asSeconds() > 0.06)
        {
            if (Counter < 3)
                Counter++;

            else
                Counter = 0;

            ThreeBirds[0].setTexture(Bird.TxOne[Counter]);
            ThreeBirds[1].setTexture(Bird.TxTwo[Counter]);
            ThreeBirds[2].setTexture(Bird.TxThree[Counter]);
            BirdTimer.restart();
        }
    }

    void TinyMovement()
    {
        if (TinyMove.getElapsedTime().asSeconds() >= 0.1 && !ToMove)
        {
            for (int i = 0; i < 3; i++)
                ThreeBirds[i].move(0, -1);

            ToMove = 1;
        }
        if (TinyMove.getElapsedTime().asSeconds() >= 0.2 && ToMove)
        {
            for (int i = 0; i < 3; i++)
                ThreeBirds[i].move(0, 1);

            ToMove = 0;
            TinyMove.restart();
        }
    }

    void ChoosingBirdThemeGUI()
    {
        if (currentGameState == GameState::BirdThemes)
        {
            if (Mouse::isButtonPressed(Mouse::Left) && Mouse::getPosition(window).x > 400 && Mouse::getPosition(window).x < 520 && Mouse::getPosition(window).y > 400 && Mouse::getPosition(window).y < 620)
            {
                BirdTheme = 0;
                currentGameState = GameState::MainMenu;
            }

            if (Mouse::isButtonPressed(Mouse::Left) && Mouse::getPosition(window).x > 800 && Mouse::getPosition(window).x < 920 && Mouse::getPosition(window).y > 400 && Mouse::getPosition(window).y < 620)
            {
                BirdTheme = 1;
                currentGameState = GameState::MainMenu;
            }

            if (Mouse::isButtonPressed(Mouse::Left) && Mouse::getPosition(window).x > 1200 && Mouse::getPosition(window).x < 1320 && Mouse::getPosition(window).y > 400 && Mouse::getPosition(window).y < 620)
            {
                BirdTheme = 2;
                currentGameState = GameState::MainMenu;
            }
        }
    }

    void drawBirdThemes()
    {
        Birds.TinyMovement();
        Lone.Draw();
        Ltwo.Draw();
        Birds.BTanimate();
        window.draw(menu.MainMenuS[5]);
        window.draw(menu.WhiteRectangles[2]);
        window.draw(menu.triangle);

        for (int i = 0; i < 3; i++)
        {
            window.draw(ForBirdTheme[i]);
            window.draw(ForBirds[i]);
            window.draw(ThreeBirds[i]);
        }
    }
}Birds;

struct dashStruct
{
    bool resetDash, dashSound, hasIncreased1, hasIncreased2, hasIncreased3, hasIncreased4, hasIncreased5, canUse, coinIncreased;
    int coins = 0;
    Clock dashTimer;
    Sound dashWOOH, dashWEE; 
    SoundBuffer dbf, dbb;
    Text coinText;
    Sprite InvisPipe; 
    Texture tx;

    void set() 
    {
        dbf.loadFromFile("swoosh-101soundboards.wav");
        dbb.loadFromFile("birdwee.wav");
        dashWOOH.setBuffer(dbf);
        dashWEE.setBuffer(dbb);

        tx.loadFromFile("GreenPipeUp.png");
        InvisPipe.setTexture(tx);
        InvisPipe.setScale(0.2, 0.9);
        InvisPipe.setPosition(280, 450);
        coinText.setFont(Score.ScoreFont);
        coinText.setScale(1.4, 1.4);
        coinText.setPosition(5, 0);
        coinText.setFillColor(Color(240, 240, 150, 255));
        coinText.setString("Coins: ");
        resetDash = 0, dashSound = 0, hasIncreased1 = 0, hasIncreased2 = 0, hasIncreased3 = 0, hasIncreased4 = 0, hasIncreased5 = 0, canUse = 0, coinIncreased = 0;
    }
    void dashSpeed();
    void Scoring();
    void coinUpdate()
    {
        if (scoreCounterForAbility % (dashGap * 10) != 0)
            coinIncreased = false;
        if (Score.Sinc > 0 && scoreCounterForAbility % (dashGap * 10) == 0 && !coinIncreased)
        {
            coins++;
            coinIncreased = true;
            dashGap++;
            scoreCounterForAbility = 0;
        }
        coinText.setString("Dash: " + to_string(coins));
    }
    void coinUse()
    {
        coins--;
        if (coins <= 0)
            coins = 0;
    }
    void useIt() {
        if (coins > 0)
            canUse = true;
        if (coins <= 0)
            canUse = false;
    }

    void pressed()
    {
        if (event.type == event.KeyPressed)
        {
            if (event.key.code == Keyboard::X && dash.canUse)
            {
                dashDo = 1;
                coinUse();
            }
        }
    }
    void draw() 
    {
        if (currentGameState == GameState::eGame and diff !=4)
            window.draw(dash.coinText);
    }
}dash;

struct ForModeControl
{
    void ControlSwitching()
    {
        if (currentGameState == GameState::eTTP && Keyboard::isKeyPressed(Keyboard::Space))
            currentGameState = GameState::eGame;


        if (currentGameState != GameState::MainMenu && currentGameState != GameState::eTTP)
            Reseting = 0;
    }

    void Reset()
    {
        if ((currentGameState == GameState::MainMenu || currentGameState == GameState::eTTP) && !Reseting)
        {
            Bird.Constructor(1.5, 300, 250);
            Pipes.Constructor();
            pp.set();
            Collide.Constructor();

            Lone.Constructor(0, 700);
            Ltwo.Constructor(1700, 700);

            Themes.Constructor();

            Tmenu.Constructor();

            Gover.Constuctor();
            Collide.collided = false;
            shieldOn = false;

            Score.Constructor(800, 100, 50);
            shieldBubble.Constructor();
            Flash.Constructor();
            scoreCounterForAbility = 0;
            dash.coins = 0;
            dashGap = 1;
            Reseting = 1;
        }
    }
} Control;

struct Gamemodes
{
    void TTPlay()
    {
        Bird.Animate();
        Bird.UpNDown();

        Tmenu.Draw();

        Bird.Draw();

        Lone.Draw();
        Ltwo.Draw();
    }
    void Playing()
    {
        if (dashDo == 0 && !dashColl)
        {
            Collide.CollisionWGround();
            Collide.CollisionMedium();
            Collide.CollisionWPipes(Pipes.PiUp);
            Collide.CollisionWPipes(Pipes.PiDown);
        }
        Bird.GUI();
        shieldBubble.Conditions();
        shieldBubble.Pos();
        Bird.Animate();
        Score.IncScore();

        if (dashDo == 1)
            dash.Scoring();
        dash.useIt();
        dash.coinUpdate();


        if(diff!=4){
            Pipes.MovePipes();
            Pipes.ResetPipesPosition();
            Pipes.Draw();
        }
        if (diff == 4) {
            ChooseTheme = 4;
            pp.movePipes();
            pp.draw();
        }

        Lone.Draw();
        Ltwo.Draw();
        Bird.Draw();

        Score.DrawScore();
    }
    void Collided()
    {
        Bird.MoveDTCol();
        Gover.medall();

        Gover.Transition();

        Score.ForGameOver();

        Themes.Draw();

        Pipes.Draw();
        pp.draw();

        Bird.Draw();

        Lone.Draw();
        Ltwo.Draw();

        Gover.Draw();

        Score.DrawScore();
        Score.DrawHighScore();
        Flash.Draw();

        window.draw(menu.MainMenuS[5]);
        window.draw(menu.WhiteRectangles[2]);
        window.draw(menu.triangle);
    }
} Mode;
    

int main()
{
    srand(static_cast<unsigned>(time(0)));
    srand(time(NULL));
    window.setPosition(Vector2i(100, 50));
    window.setFramerateLimit(60);
    setAssets();
    Birds.Constructor();
    
    while (window.isOpen())
    {
       
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
            transition();
            dash.pressed();

            if (currentGameState == GameState::eGame || currentGameState == GameState::eTTP)
                Bird.GUI();
        }
        if (currentGameState == GameState::eGame)
            Difficulty.DifficultySettings();
        Control.ControlSwitching();
        Control.Reset();
        dash.dashSpeed();
        level.level4tran();
        Score.hsSetup();
        draw();
        //cout << Mouse::getPosition(window).x << " " << Mouse::getPosition(window).y << endl;
    }
    return 0;
}

void setAssets()
{
    newLevelMusic.openFromFile("spooky-126761.mp3");
    newLevelMusic.setVolume(30);
    Bird.Constructor(2, 500, 350);
    menu.set();
    level.set();
    Themes.set();
    setFonts();
    dash.set();
    credits.set();
    pp.set();
}

void draw()
{
    if (currentGameState != GameState::GameOver)
    {
        Lone.MoveGrounds();
        Ltwo.MoveGrounds();
    }

    window.clear();
    Themes.Draw();
    switch (currentGameState)
    {
    case MainMenu:
        menu.set(); // to change bird colour in main menu on bird themes button as user changes bird theme
        menu.draw();
        break;
    case eTTP:
        Mode.TTPlay();
        break;
    case eGame:
        Mode.Playing();
        shieldBubble.Draw();
        break;
    case eDifficulty:
        level.draw();
        break;
    case Credits:
        credits.draw();
        break;
    case eThemes:
        Themes.draw();
        break;
    case BirdThemes:
        Birds.drawBirdThemes();
        break;
    case GameOver:
        Mode.Collided();
        break;
    }
    AnimateCredits();
    dash.draw();
    //window.draw(pp.invisPIPE);
    window.display();
}
void transition()
{
    Themes.ChoosingThemeGUI();
    Birds.ChoosingBirdThemeGUI();
    Gover.GameOverGUI();
    //if(currentGameState == GameState::eDifficulty)
    //level.level4tran();

    if (event.type == event.MouseButtonPressed)
    {
        if (event.key.code == Mouse::Left && currentGameState == GameState::eTTP && !press)
        {
            Vector2i mousePos = Mouse::getPosition(window);
            if (mousePos.x > 6 && mousePos.x < 96 && mousePos.y > 7 && mousePos.y < 57)
            {
                currentGameState = GameState::eDifficulty;
                press = true;
            }
        }

        //return
        if (event.key.code == Mouse::Left && currentGameState != GameState::eGame && !press)
        {
            Vector2i mousePos = Mouse::getPosition(window);
            if (mousePos.x > 6 && mousePos.x < 96 && mousePos.y > 7 && mousePos.y < 57)
            {
                currentGameState = GameState::MainMenu;
                press = true;
                if (diff == 4) {
                    ChooseTheme = 0;
                    //diff = 1;
                }
            }
        }

        //button press
        if (event.key.code == Mouse::Left && currentGameState == GameState::MainMenu && !press)
        {
            Vector2i mousePos = Mouse::getPosition(window);
            if (mousePos.x > 500 && mousePos.x < 654 && mousePos.y > 550 && mousePos.y < 634)
            {
                currentGameState = GameState::eDifficulty;
                press = true;
            }

        }

        //themes
        if (event.key.code == Mouse::Left && currentGameState == GameState::MainMenu && !press)
        {
            Vector2i mousePos = Mouse::getPosition(window);
            if (mousePos.x > 900 && mousePos.x < 1053 && mousePos.y > 550 && mousePos.y < 634)
            {
                currentGameState = GameState::eThemes;
                press = true;
            }
        }

        //credits
        if (event.key.code == Mouse::Left && currentGameState == GameState::MainMenu && !press)
        {
            Vector2i mousePos = Mouse::getPosition(window);
            if (mousePos.x > 700 && mousePos.x < 852 && mousePos.y > 550 && mousePos.y < 635)
            {
                currentGameState = GameState::Credits;
                press = true;
            }
        }

        // levels
        if (event.key.code == Mouse::Left && currentGameState == GameState::eDifficulty && !press)
        {
            Vector2i mousePos = Mouse::getPosition(window);
            if (mousePos.x > 736 && mousePos.x < 939 && mousePos.y > 150 && mousePos.y < 262)
            {
                diff = 0;
                currentGameState = GameState::eTTP;
                press = true;
            }

            if (mousePos.x > 736 && mousePos.x < 939 && mousePos.y > 321 && mousePos.y < 434)
            {
                diff = 1;
                currentGameState = GameState::eTTP;
                press = true;
            }
            if (mousePos.x > 736 && mousePos.x < 939 && mousePos.y > 492 && mousePos.y < 602)
            {
                diff = 2;
                currentGameState = GameState::eTTP;
                press = true;
            }
            if (mousePos.x > 1561 and mousePos.x < 1663 and mousePos.y > 754 and mousePos.y < 796) {
                diff = 4;
                ChooseTheme = 4;
                currentGameState = GameState::eTTP;
                press = true;
            }
        }


        // Bird Themes
        if (event.key.code == Mouse::Left && currentGameState == GameState::MainMenu && !press)
        {
            Vector2i mousePos = Mouse::getPosition(window);
            if (mousePos.x > 1100 && mousePos.x < 1250 && mousePos.y>550 && mousePos.y < 790)
            {
                currentGameState = GameState::BirdThemes;
                press = true;
            }
        }

    }

    if (event.type == Event::MouseButtonReleased)
    {
        press = false;
    }
}
void AnimateCredits() // for credits
{
    if (currentGameState == GameState::Credits)
    {
        credits.move();
        credits.wingMove();
    }

    else
        credits.ResetCredits();
}
void dashStruct::dashSpeed()
{

    if (currentGameState == GameState::eGame)
    {
        if (!dashColl)
            dashTimer2.restart();
        if (dashTimer2.getElapsedTime().asSeconds() > 0.6)
            dashColl = false;
        if (dashDo == 1 && !dash.resetDash)
        {
            dash.dashTimer.restart();
            dash.resetDash = true;
        }

        if (dashDo == 1 && dash.resetDash)
        {
            if (!dash.dashSound)
            {
                dash.dashSound = true;
                dashWOOH.play();
                dashWEE.play();
            }

            Pipes.PiDown[0].move(-50, 0);
            Pipes.PiUp[0].move(-50, 0);
            Pipes.PiDown[1].move(-50, 0);
            Pipes.PiUp[1].move(-50, 0);
            Pipes.PiDown[2].move(-50, 0);
            Pipes.PiUp[2].move(-50, 0);
            Pipes.PiDown[3].move(-50, 0);
            Pipes.PiUp[3].move(-50, 0);
            Pipes.PiDown[4].move(-50, 0);
            Pipes.PiUp[4].move(-50, 0);

            if (dash.dashTimer.getElapsedTime().asSeconds() > 0.3)
            {
                dashDo = 0;
                dash.resetDash = false;
                dash.dashSound = false;
                dashColl = true;
            }
        }
    }
}
void dashStruct::Scoring()
{
    if (currentGameState == GameState::eGame)
    {
        if (InvisPipe.getGlobalBounds().intersects(Pipes.PiUp[0].getGlobalBounds()) && !hasIncreased1)
        {
            Score.Sinc++;
            hasIncreased1 = true;
        }
        if (!InvisPipe.getGlobalBounds().intersects(Pipes.PiUp[0].getGlobalBounds()))
            hasIncreased1 = false;

        if (InvisPipe.getGlobalBounds().intersects(Pipes.PiUp[1].getGlobalBounds()) && !hasIncreased2)
        {
            Score.Sinc++;
            hasIncreased2 = true;
        }
        if (!InvisPipe.getGlobalBounds().intersects(Pipes.PiUp[1].getGlobalBounds()))
            hasIncreased2 = false;

        if (InvisPipe.getGlobalBounds().intersects(Pipes.PiUp[2].getGlobalBounds()) && !hasIncreased3)
        {
            Score.Sinc++;
            hasIncreased3 = true;
        }
        if (!InvisPipe.getGlobalBounds().intersects(Pipes.PiUp[2].getGlobalBounds()))
            hasIncreased3 = false;

        if (InvisPipe.getGlobalBounds().intersects(Pipes.PiUp[3].getGlobalBounds()) && !hasIncreased4)
        {
            Score.Sinc++;
            hasIncreased4 = true;
        }
        if (!InvisPipe.getGlobalBounds().intersects(Pipes.PiUp[3].getGlobalBounds()))
            hasIncreased4 = false;

        if (InvisPipe.getGlobalBounds().intersects(Pipes.PiUp[4].getGlobalBounds()) && !hasIncreased5)
        {
            Score.Sinc++;
            hasIncreased5 = true;
        }
        if (!InvisPipe.getGlobalBounds().intersects(Pipes.PiUp[4].getGlobalBounds()))
            hasIncreased5 = false;
    }
}
