#include <algorithm>
#include <array>
#include <chrono>
#include <condition_variable>
#include <format>
#include <functional>
#include <iostream>
#include <mutex>
#include <thread>

#include "src/mutex.hpp"

const int glutton_count = 3;
const int eaten_limit = 10'000;

enum class Outcome
{
    running,
    fired,
    no_salary,
    resigned
};

struct Simulation
{
    std::array<int, glutton_count> dishes{3000, 3000, 3000};
    std::array<int, glutton_count> eaten{};
    custom::mutex mutex;
    std::condition_variable_any turn;
    int round = 0;
    int waiting_gluttons = 0;
    int alive = glutton_count;
    Outcome outcome = Outcome::running;
};

void eat_nuggets(Simulation &simulation, int index, int gluttony)
{
    int last_round = 0;
    std::unique_lock<custom::mutex> lock(simulation.mutex);
    while (simulation.outcome == Outcome::running)
    {
        simulation.turn.wait(lock, [&]
                             { return simulation.round > last_round || simulation.outcome != Outcome::running; });
        if (simulation.outcome != Outcome::running)
        {
            return;
        }

        last_round = simulation.round;
        int portion = std::min(gluttony, simulation.dishes[index]);
        simulation.dishes[index] -= portion;
        simulation.eaten[index] += portion;
        simulation.waiting_gluttons--;

        bool burst = simulation.eaten[index] > eaten_limit;
        if (burst)
        {
            simulation.alive--;
        }

        if (simulation.dishes[index] == 0)
        {
            simulation.outcome = Outcome::fired;
        }
        else if (simulation.alive == 0)
        {
            simulation.outcome = Outcome::no_salary;
        }

        simulation.turn.notify_all();
        if (burst)
        {
            return;
        }
    }
}

void cook_nuggets(Simulation &simulation, int efficiency_factor)
{
    std::unique_lock<custom::mutex> lock(simulation.mutex);
    auto next_round = std::chrono::steady_clock::now();
    auto deadline = next_round + std::chrono::seconds{5};
    int nuggets_per_dish = efficiency_factor / glutton_count;

    while (simulation.outcome == Outcome::running)
    {
        if (simulation.turn.wait_until(lock, next_round, [&]
                                       { return simulation.outcome != Outcome::running; }))
        {
            break;
        }
        if (std::chrono::steady_clock::now() >= deadline)
        {
            simulation.outcome = Outcome::resigned;
            break;
        }

        for (int &dish : simulation.dishes)
        {
            dish += nuggets_per_dish;
        }
        simulation.waiting_gluttons = simulation.alive;
        simulation.round++;
        simulation.turn.notify_all();

        if (!simulation.turn.wait_until(lock, deadline, [&]
                                        { return simulation.waiting_gluttons == 0 || simulation.outcome != Outcome::running; }))
        {
            simulation.outcome = Outcome::resigned;
            break;
        }
        next_round = std::min(std::chrono::steady_clock::now() + std::chrono::milliseconds{100}, deadline);
    }

    simulation.turn.notify_all();
}

void run_simulation(std::array<int, glutton_count> gluttony, int efficiency_factor)
{
    Simulation simulation;
    std::cout << std::format("gluttony: {}, {}, {} | efficiency_factor: {}\n",
                             gluttony[0], gluttony[1], gluttony[2], efficiency_factor)
              << std::flush;

    std::array<std::thread, glutton_count> gluttons;
    for (int i = 0; i < glutton_count; i++)
    {
        gluttons[i] = std::thread(eat_nuggets, std::ref(simulation), i, gluttony[i]);
    }
    std::thread cook(cook_nuggets, std::ref(simulation), efficiency_factor);

    cook.join();
    for (std::thread &glutton : gluttons)
    {
        glutton.join();
    }

    std::cout << std::format("rounds: {} | alive: {}\n", simulation.round, simulation.alive);
    for (int i = 0; i < glutton_count; i++)
    {
        std::cout << std::format("Glutton {} | eaten: {} | on dish: {}\n",
                                 i + 1, simulation.eaten[i], simulation.dishes[i]);
    }

    switch (simulation.outcome)
    {
    case Outcome::fired:
        std::cout << "The cook was fired.\n\n";
        break;
    case Outcome::no_salary:
        std::cout << "The cook was not paid.\n\n";
        break;
    case Outcome::resigned:
        std::cout << "The cook resigned.\n\n";
        break;
    case Outcome::running:
        break;
    }
}

int main()
{
    run_simulation({1501, 1000, 500}, 3);
    run_simulation({3000, 2500, 2000}, 9000);
    run_simulation({3, 2, 1}, 9);
    return 0;
}
