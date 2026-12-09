
#include <iostream>   // Provides input and output operations.
#include <cstdlib>    // Provides rand(), srand(), and system().
#include <ctime>      // Provides time() for random number initialization.
#include <string>     // Provides the string data type.

using namespace std;


//==================================================
// 1. ENUMS
//==================================================

// Represents the available choices in the game.
enum enChoice
{
    Stone = 1,
    Paper = 2,
    Scisser = 3
};

// Represents the possible winners of a round or game.
enum enWinner
{
    Player1 = 1,
    Computer = 2,
    Draw = 3
};


//==================================================
// 2. STRUCTS
//==================================================

// Stores all information related to a single round.
struct stRoundInfo
{
    int RoundNum;
    enChoice PlayerChoice;
    enChoice ComputerChoice;
    enWinner HowWinner;
    string RoundDraw = "";
};

// Stores the final statistics and results of the game.
struct stGameResult
{
    short GameRound;
    short PlayerWonTime;
    short ComputerWonTime;
    short DrawTime;
    enWinner Winner;
    string FinalWinner = "";
};


//==================================================
// 3. BASIC FUNCTIONS
//==================================================

// Generates a random number within the specified range.
int RandomNumber(int From, int To)
{
    return rand() % (To - From + 1) + From;
}


// Converts the winner enum value into its corresponding text.
string WinnerName(enWinner WinnerName)
{
    string Text[3] = { "Player1", "Computer", "(Draw)" };

    return Text[WinnerName - 1];
}


// Converts the choice enum value into its corresponding text.
string ChoiceName(enChoice ChoiceName)
{
    string Text[3] = { "Stone", "Paper", "Scisser" };

    return Text[ChoiceName - 1];
}


// Generates tab characters to format the output.
string Tabs(short NumberOfTabs)
{
    string T = "";

    for (int i = 1; i <= NumberOfTabs; i++)
    {
        T += "\t";
    }

    return T;
}


//==================================================
// 4. PLAYER AND COMPUTER CHOICE FUNCTIONS
//==================================================

// Reads the player's choice and validates the entered value.
enChoice ReadChoicePlayer()
{
    int Choice;

    do
    {
        cout << "Your Choice [1]:Stone, [2]:Paper, [3]:Scisser ?";
        cin >> Choice;

    } while (Choice < 1 || Choice > 3);

    return (enChoice)Choice;
}


// Generates a random choice for the computer.
enChoice GetChoiceComputer()
{
    return (enChoice)RandomNumber(1, 3);
}


//==================================================
// 5. WINNER DETERMINATION FUNCTIONS
//==================================================

// Determines the winner of a single round based on both choices.
enWinner WinnerTheRound(stRoundInfo RoundInfo)
{
    // Both players selected the same choice.
    if (RoundInfo.ComputerChoice == RoundInfo.PlayerChoice)
    {
        return enWinner::Draw;
    }

    switch (RoundInfo.PlayerChoice)
    {
        case enChoice::Stone:

            if (RoundInfo.ComputerChoice == enChoice::Paper)
            {
                return enWinner::Computer;
            }

            break;


        case enChoice::Paper:

            if (RoundInfo.ComputerChoice == enChoice::Scisser)
            {
                return enWinner::Computer;
            }

            break;


        case enChoice::Scisser:

            if (RoundInfo.ComputerChoice == enChoice::Stone)
            {
                return enWinner::Computer;
            }

            break;
    }

    // If the computer does not win, the player wins the round.
    return enWinner::Player1;
}


// Determines the overall game winner using the total win counts.
enWinner HowWinnerGame(short PlayerWonTime, short ComputerWonTime)
{
    if (PlayerWonTime > ComputerWonTime)
    {
        return enWinner::Player1;
    }

    else if (ComputerWonTime > PlayerWonTime)
    {
        return enWinner::Computer;
    }

    else
    {
        return enWinner::Draw;
    }
}


//==================================================
// 6. SCREEN AND DISPLAY FUNCTIONS
//==================================================

// Changes the Windows console color according to the winner.
void setWinnerScreenColor(enWinner Winner)
{
    switch (Winner)
    {
        case enWinner::Player1:

            system("color 2F");
            break;


        case enWinner::Computer:

            system("color 4F");
            cout << "\a";
            break;


        default:

            system("color 6F");
            break;
    }
}


// Displays the information and winner of the current round.
void PrintRoundGame(stRoundInfo RInfo)
{
    cout << "\n\n________Round[" << RInfo.RoundNum << "]_______________" << endl;

    cout << "Player1 Choice  :" << ChoiceName(RInfo.PlayerChoice) << endl;
    cout << "Computer Choice :" << ChoiceName(RInfo.ComputerChoice) << endl;
    cout << "Round Winner    :" << RInfo.RoundDraw << endl;

    cout << "____________________________________________" << endl;

    // Changes the screen color according to the round winner.
    setWinnerScreenColor(RInfo.HowWinner);
}


// Clears the Windows console screen and restores its default color.
void ClearScreen()
{
    system("cls");
    system("color 0F");
}


// Displays the game over message.
void ShowGameOverScreen()
{
    cout << endl << Tabs(2) << "--------------------------------------------\n";

    cout << Tabs(2) << "           +++  G a m e  O v e r  +++         \n";

    cout << Tabs(2) << "--------------------------------------------\n\n";
}


// Displays the final statistics and result of the game.
void PrintPlayGame(stGameResult PlayGameInfo)
{
    cout << Tabs(2) << "-------------- [Game Results] --------------\n";

    cout << Tabs(2) << "Round time         :" << PlayGameInfo.GameRound << endl;
    cout << Tabs(2) << "Player1 Won time   :" << PlayGameInfo.PlayerWonTime << endl;
    cout << Tabs(2) << "Computer Won time  :" << PlayGameInfo.ComputerWonTime << endl;
    cout << Tabs(2) << "Draw time          :" << PlayGameInfo.DrawTime << endl;
    cout << Tabs(2) << "Final Winner       :" << PlayGameInfo.FinalWinner << endl;

    cout << Tabs(2) << "-----------------------------------------\n";

    // Changes the screen color according to the final winner.
    setWinnerScreenColor(PlayGameInfo.Winner);
}


//==================================================
// 7. GAME RESULT FUNCTIONS
//==================================================

// Collects all game statistics and returns the final result structure.
stGameResult FillGameResult(
    short GameRound,
    short PlayerWonTime,
    short ComputerWonTime,
    short DrawTime)
{
    stGameResult GameResult;

    // Store the total number of rounds and each player's results.
    GameResult.GameRound = GameRound;
    GameResult.PlayerWonTime = PlayerWonTime;
    GameResult.ComputerWonTime = ComputerWonTime;
    GameResult.DrawTime = DrawTime;

    // Determine the overall winner using the collected statistics.
    GameResult.Winner = HowWinnerGame(PlayerWonTime, ComputerWonTime);

    // Convert the final winner into readable text.
    GameResult.FinalWinner = WinnerName(GameResult.Winner);

    return GameResult;
}


//==================================================
// 8. MAIN GAME LOGIC
//==================================================

// Runs all rounds and tracks the number of wins and draws.
stGameResult PlayGame(short HowRoundNumber)
{
    stRoundInfo RoundInfo;

    // Initialize all game statistics.
    short PlayerWonTime = 0;
    short ComputerWonTime = 0;
    short DrawTime = 0;

    // Repeat the game according to the selected number of rounds.
    for (int GameRound = 1; GameRound <= HowRoundNumber; GameRound++)
    {
        cout << "\n Round [" << GameRound << "] begins :" << endl;

        // Collect the current round information.
        RoundInfo.RoundNum = GameRound;
        RoundInfo.PlayerChoice = ReadChoicePlayer();
        RoundInfo.ComputerChoice = GetChoiceComputer();

        // Determine the winner of the current round.
        RoundInfo.HowWinner = WinnerTheRound(RoundInfo);

        // Convert the round winner into readable text.
        RoundInfo.RoundDraw = WinnerName(RoundInfo.HowWinner);


        // Update the appropriate winner counter.
        if (RoundInfo.HowWinner == enWinner::Computer)
        {
            ComputerWonTime++;
        }

        else if (RoundInfo.HowWinner == enWinner::Player1)
        {
            PlayerWonTime++;
        }

        else
        {
            DrawTime++;
        }


        // Display the current round information.
        PrintRoundGame(RoundInfo);
    }

    // Return the complete game statistics and final result.
    return FillGameResult(
        HowRoundNumber,
        PlayerWonTime,
        ComputerWonTime,
        DrawTime);
}


//==================================================
// 9. GAME SETTINGS FUNCTIONS
//==================================================

// Reads and validates the number of rounds selected by the user.
short ReadHowManyRounds()
{
    short Roumds = 1;

    do
    {
        cout << "How Many round number?";
        cin >> Roumds;

    } while (Roumds < 1 || Roumds > 10);

    // Return the validated number of rounds.
    return Roumds;
}


//==================================================
// 10. GAME CONTROL FUNCTIONS
//==================================================

// Starts the game and allows the user to play again.
void StartGame()
{
    char PlayAgin = 'y';

    do
    {
        // Prepare the screen before starting a new game.
        ClearScreen();

        // Run the game and receive its final results.
        stGameResult Result = PlayGame(ReadHowManyRounds());

        // Display the final game results.
        ShowGameOverScreen();
        PrintPlayGame(Result);


        // Ask the user whether to start another game.
        cout << endl << Tabs(3) << "Do you want to play again? Y/N?";

        cin >> PlayAgin;

    } while (PlayAgin == 'Y' || PlayAgin == 'y');
}


//==================================================
// 11. MAIN FUNCTION
//==================================================

int main()
{
    // Initialize the random number generator.
    srand((unsigned)time(NULL));

    // Start the game.
    StartGame();

    return 0;
}
