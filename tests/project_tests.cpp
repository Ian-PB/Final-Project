#include <gtest/gtest.h>
#include "raylib.h"
#include "Player.h"

TEST(Player, VisitAllStates) {
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        Player p(0);
        p.SwapState(p.groundedState);
        EXPECT_EQ(p.GetState(), State::Grounded);
    }

    CloseWindow();
}