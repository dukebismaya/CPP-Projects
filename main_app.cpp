// A simple bouncing ball simulation using SDL3 By Bismaya Jyoti Dalei
#include <SDL3/SDL.h>
#include <iostream>
#include <vector>
#include <cmath>

const int WIDTH = 900;
const int HEIGHT = 600;
const double GRAVITY = 0.2;
const double DAMPENING = 0.85;
const int TRAJECTORY_LENGTH = 100;

const Uint32 COLOR_WHITE = 0xFFFFFFFF;
const Uint32 COLOR_BLACK = 0x00000000;
const Uint32 COLOR_BACKGROUND = 0xFF0a0a0a;
const Uint32 COLOR_BACKGROUND_BOTTOM = 0xFF1a1a1a;
const Uint32 COLOR_BALL_CORE = 0xFFffffff;
const Uint32 COLOR_BALL_GLOW = 0xFFff8c00;
const Uint32 COLOR_TRAJECTORY = 0xFFff6600;

struct Circle
{
    double x;
    double y;
    double radius;
    double vx;
    double vy;
    Uint32 color;
};

void FillCircle(SDL_Surface *surface, Circle circle);

void FillCircle(SDL_Surface *surface, Circle circle)
{
    double lowX = circle.x - circle.radius;
    double lowY = circle.y - circle.radius;
    double highX = circle.x + circle.radius;
    double highY = circle.y + circle.radius;

    double radius_sq = circle.radius * circle.radius;

    for (double x = lowX; x < highX; x++)
    {
        for (double y = lowY; y < highY; y++)
        {
            if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
                continue;

            double dx = x - circle.x;
            double dy = y - circle.y;
            double dist_sq = dx * dx + dy * dy;

            if (dist_sq < radius_sq)
            {
                SDL_Rect pixel = {(int)x, (int)y, 1, 1};
                SDL_FillSurfaceRect(surface, &pixel, circle.color);
            }
        }
    }
}

void FillCircleWithGlow(SDL_Surface *surface, Circle circle, bool withGlow = true)
{
    if (withGlow && circle.radius > 20)
    {
        for (int glowLayer = 3; glowLayer >= 1; glowLayer--)
        {
            double glowRadius = circle.radius + (glowLayer * 12);
            double lowX = circle.x - glowRadius;
            double lowY = circle.y - glowRadius;
            double highX = circle.x + glowRadius;
            double highY = circle.y + glowRadius;
            double radius_sq = glowRadius * glowRadius;

            for (double x = lowX; x < highX; x++)
            {
                for (double y = lowY; y < highY; y++)
                {
                    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
                        continue;

                    double dx = x - circle.x;
                    double dy = y - circle.y;
                    double dist_sq = dx * dx + dy * dy;

                    if (dist_sq < radius_sq && dist_sq > (circle.radius * circle.radius))
                    {
                        double dist = sqrt(dist_sq);
                        double alpha = 1.0 - ((dist - circle.radius) / (glowRadius - circle.radius));
                        alpha = pow(alpha, 2.0) * 0.15 / glowLayer;

                        Uint8 glowR = (COLOR_BALL_GLOW >> 16) & 0xFF;
                        Uint8 glowG = (COLOR_BALL_GLOW >> 8) & 0xFF;
                        Uint8 glowB = COLOR_BALL_GLOW & 0xFF;

                        double bgRatio = y / HEIGHT;
                        Uint8 bgR = ((COLOR_BACKGROUND >> 16) & 0xFF) * (1 - bgRatio) + ((COLOR_BACKGROUND_BOTTOM >> 16) & 0xFF) * bgRatio;
                        Uint8 bgG = ((COLOR_BACKGROUND >> 8) & 0xFF) * (1 - bgRatio) + ((COLOR_BACKGROUND_BOTTOM >> 8) & 0xFF) * bgRatio;
                        Uint8 bgB = (COLOR_BACKGROUND & 0xFF) * (1 - bgRatio) + (COLOR_BACKGROUND_BOTTOM & 0xFF) * bgRatio;

                        Uint8 finalR = std::min(255, (int)(bgR + glowR * alpha));
                        Uint8 finalG = std::min(255, (int)(bgG + glowG * alpha));
                        Uint8 finalB = std::min(255, (int)(bgB + glowB * alpha));

                        SDL_Rect pixel = {(int)x, (int)y, 1, 1};
                        Uint32 glowColor = 0xFF000000 | (finalR << 16) | (finalG << 8) | finalB;
                        SDL_FillSurfaceRect(surface, &pixel, glowColor);
                    }
                }
            }
        }
    }

    FillCircle(surface, circle);
}

void Step(Circle *circle)
{
    circle->x += circle->vx;
    circle->y += circle->vy;
    circle->vy += GRAVITY;

    if (circle->y + circle->radius > HEIGHT)
    {
        circle->y = HEIGHT - circle->radius;
        circle->vy = -circle->vy * DAMPENING;
    }
    if (circle->y - circle->radius < 0)
    {
        circle->y = circle->radius;
        circle->vy = -circle->vy * DAMPENING;
    }
    if (circle->x + circle->radius > WIDTH)
    {
        circle->x = WIDTH - circle->radius;
        circle->vx = -circle->vx * DAMPENING;
    }
    if (circle->x - circle->radius < 0)
    {
        circle->x = circle->radius;
        circle->vx = -circle->vx * DAMPENING;
    }
}

void UpdateTrajectory(std::vector<Circle> &trajectory, Circle currentCircle)
{
    for (size_t i = 0; i < trajectory.size() - 1; i++)
    {
        trajectory[i] = trajectory[i + 1];
    }

    Circle trailDot = currentCircle;
    trailDot.radius = 10;
    trailDot.color = COLOR_TRAJECTORY;

    trajectory.back() = trailDot;
}

int main(int argc, char *argv[])
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "Bouncy Ball",
        WIDTH, HEIGHT,
        SDL_WINDOW_BORDERLESS);

    if (!window)
    {
        std::cerr << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        return 1;
    }

    SDL_Surface *surface = SDL_GetWindowSurface(window);

    Circle ball;
    ball.x = WIDTH / 2.0;
    ball.y = HEIGHT / 2.0;
    ball.radius = 35;
    ball.vx = 18.0;
    ball.vy = 8.0;
    ball.color = COLOR_BALL_CORE;

    std::vector<Circle> trajectory(TRAJECTORY_LENGTH);
    for (int i = 0; i < TRAJECTORY_LENGTH; i++)
    {
        trajectory[i] = {-100, -100, 5, 0, 0, COLOR_TRAJECTORY};
    }

    bool simulation_running = true;
    SDL_Event event;

    while (simulation_running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                simulation_running = false;
            }
            if (event.type == SDL_EVENT_KEY_DOWN)
            {
                if (event.key.key == SDLK_SPACE)
                {
                    simulation_running = false;
                }
            }
        }

        FillCircle(surface, ball);
        Step(&ball);
        UpdateTrajectory(trajectory, ball);

        for (int y = 0; y < HEIGHT; y++)
        {
            double ratio = (double)y / HEIGHT;
            Uint8 r = ((COLOR_BACKGROUND >> 16) & 0xFF) * (1 - ratio) + ((COLOR_BACKGROUND_BOTTOM >> 16) & 0xFF) * ratio;
            Uint8 g = ((COLOR_BACKGROUND >> 8) & 0xFF) * (1 - ratio) + ((COLOR_BACKGROUND_BOTTOM >> 8) & 0xFF) * ratio;
            Uint8 b = (COLOR_BACKGROUND & 0xFF) * (1 - ratio) + (COLOR_BACKGROUND_BOTTOM & 0xFF) * ratio;
            Uint32 color = 0xFF000000 | (r << 16) | (g << 8) | b;

            SDL_Rect line = {0, y, WIDTH, 1};
            SDL_FillSurfaceRect(surface, &line, color);
        }

        for (int i = 0; i < TRAJECTORY_LENGTH; i++)
        {
            Circle t = trajectory[i];
            double ratio = (double)i / TRAJECTORY_LENGTH;
            t.radius = ratio * 8.0;

            if (t.x > 0 && t.y > 0)
            {
                for (int glow = 2; glow >= 0; glow--)
                {
                    double glowRad = t.radius + glow * 3;
                    Circle glowCircle = t;
                    glowCircle.radius = glowRad;

                    double alpha = ratio * 0.4 / (glow + 1);
                    Uint8 r = ((COLOR_TRAJECTORY >> 16) & 0xFF) * alpha;
                    Uint8 g = ((COLOR_TRAJECTORY >> 8) & 0xFF) * alpha;
                    Uint8 b = (COLOR_TRAJECTORY & 0xFF) * alpha;
                    glowCircle.color = 0xFF000000 | (r << 16) | (g << 8) | b;

                    FillCircle(surface, glowCircle);
                }
            }
        }

        FillCircleWithGlow(surface, ball, true);
        SDL_UpdateWindowSurface(window);
        SDL_Delay(16);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}