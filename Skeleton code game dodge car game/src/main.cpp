#include "Game.h"
#include "constants.h"
#include <iostream>

/*int main ()
{
    Game g { "Pong Program", screen_width, screen_height };
    g.start ();
}*/
int main()
{
    try
    {
        Game game("Car Dodging Game", WINDOW_WIDTH, WINDOW_HEIGHT);
        game.start();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    catch (...)
    {
        std::cerr << "Unknown error occurred!" << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
