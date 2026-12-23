//
// Created by vat on 09/06/2026.
//

#include "Game.h"
#include "player_classes/player_class_headers.h"
#include "enemy_classes/enemy_class_headers.h"
#include <iostream>
#include <algorithm>
#include <format>

#include <filesystem>
#include <cstdlib>

using namespace std;

Game::Game() {
    // ---------------------------------------------------
    // Map generation debug mode
    // ---------------------------------------------------

    // char debug;
    // std::cout << "Generate debug maps? (y/n): ";
    // std::cin >> debug;
    //
    // if (debug == 'y' || debug == 'Y')
    // {
    //     int amount;
    //     std::cout << "How many maps? ";
    //     std::cin >> amount;
    //
    //     namespace fs = std::filesystem;
    //
    //     fs::remove_all("generated_maps");
    //     fs::create_directory("generated_maps");
    //
    //     for (int i = 1; i <= amount; i++)
    //     {
    //         Map map;
    //
    //         std::string dot =
    //             "generated_maps/map_" + std::to_string(i) + ".dot";
    //
    //         std::string png =
    //             "generated_maps/map_" + std::to_string(i) + ".png";
    //
    //         map.ExportGraph(dot);
    //
    //         std::string command =
    //             "dot -Tpng \"" + dot + "\" -o \"" + png + "\"";
    //
    //         std::system(command.c_str());
    //     }
    //
    //     std::cout << "\nFinished generating "
    //               << amount
    //               << " maps.\n";
    //
    //     std::system("start generated_maps");
    //
    //     std::exit(0);
    // }

    // ---------------------------------------------------
    // Normal game
    // ---------------------------------------------------

    //TODO: character creation
    player = new Schizophrenic("Horacio");
    //player->ChangeSanity(-15);

    //player->AddItem(ItemID::Bandage, 5);
    // player->AddItem(ItemID::Antidote, 2);
    // player->AddItem(ItemID::Syringe);
    // player->AddItem(ItemID::Adrenaline);
    // player->AddItem(ItemID::Sedatives);
    // player->AddStatusEffect(StatusEffectId::Poison);

    //player->SetLevel(100);

    //TODO: map logic stuff
    map = new Map();
    std::filesystem::remove_all("generated_maps");
    std::filesystem::create_directory("generated_maps");
    std::string dot = "generated_maps/map.dot";
    map->ExportGraph(dot);
    std::string command = "dot -Tpng \"" + dot + "\" -o \"" + "generated_maps/map.png" + "\"";
    std::system(command.c_str());

    current_room = map->start;
    map->RevealRoom(current_room);
    state = GameState::Exploration;
}

void ClearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}


void Game::PrintTitle() {
    cout << "\n";
    cout << "====================================\n";
    cout << "          ASYLUM NEEDED\n";
    cout << "====================================\n";
}

void Game::PrintRoom() {
    cout << "\n";
    cout << format("Room {}:\n", current_room->room_number );
    cout << current_room->description << "\n";
    cout << "\n";
    cout << "Exits:\n";
    for (const string& s : current_room->GetExits())
        cout << s << "\n";

    if (!current_room->GetEnemies().empty()) {
        cout << "\n";
        PrintEnemies();
    }

    if (!current_room->GetItems().empty()) {
        cout << "\n";
        cout << "Items:\n";
        PrintItems();
    }
}

void Game::PrintItems() {
    int count = 1;
    for ( auto& item : current_room->GetItems()) {
        string print_item = format("[{}] {} x{}\n", count, item->ToString(), item->quantity);
        cout << print_item;
        count++;
    }
}

void Game::PrintEnemies() {
    cout << "\n";
    cout << "Enemies:\n";

    int count = 1;
    for ( Enemy* enemy : current_room->GetEnemies()) {
        string print_enemy = format("[{}] {} ({}/{}) lv.{}\n", count, enemy->name, enemy->hp, enemy->max_hp, enemy->level);
        if (enemy->isBoss()) {
            // Transform name to uppercase
            string uppercase_name = enemy->name;
            std::transform(uppercase_name.begin(), uppercase_name.end(), uppercase_name.begin(), [](unsigned char c) { return std::toupper(c); });

            print_enemy = format(
                "\n==============================\n"
                       "{}\n"
                       "HP:[{}] ({}/{})\n"
                       "lv.{}\n"
                       "==============================\n"
                       , uppercase_name, enemy->GetBossBar(), enemy->hp, enemy->max_hp, enemy->level
                       );
        }
        cout << print_enemy;
        count++;
    }
}

void Game::PrintPlayer() {
    cout << "\n";
    string print_name = format(
        "{}:\nhp ({}/{})\nlv. {} ({}/{})\nsanity ({}/100)\n",
        player->name,
        player->hp,
        player->max_hp,
        player->level,
        player->GetXP(),
        player->XPToNextLevel(),
        player->GetSanity()
        );
    cout << print_name;

    if (!player->status_effects.empty()) {
        PrintStatusEffects();
    }

    if (!player->inventory.empty()) {
        //player->PrintInventory();
    }
}

void Game::PrintStatusEffects() {
    cout << "\n";
    cout << "Status Effects:\n";
    for (auto& effect : player->status_effects) {
        // formatting, if stack is only 1, then don't display stack, else display xNumber
        string stack = effect->stack == 1 ? " " : format(" x{} ", effect->stack);
        string remaining_turns = effect->remaining_turns == PERMANENT_EFFECT ? "" : format("({})", effect->remaining_turns);
        cout << format("{}{}{}\n", effect->ToString(), stack, remaining_turns);
    }
}

void Game::PrintLogs() {
    if (current_combat_context != nullptr) {
        if (!current_combat_context->combat_log.empty()) {
            PrintCombatLog();
        }
    }
    else if (!game_log.empty())
        PrintGameLog();
}

void Game::PrintCombatLog() {
    cout << "\n";
    cout << "Combat Log:\n";

    for ( auto& log : current_combat_context->combat_log) {
        cout << log << "\n";
    }
}

void Game::PrintGameLog() {
    cout << "\n";
    cout << "Game Log:\n";

    for ( auto& log : game_log) {
        cout << log << "\n";
    }
}

void Game::PrintExplorationChoices() {
    cout << "\n";
    cout << "------------------------------------\n";
    cout << "Enter a number to choose the action:\n";
    cout << "[1] move\n";
    cout << "[2] inventory\n";
    if (!current_room->GetItems().empty())
        cout << "[3] pick up item\n";
    cout << "\n";
}

void Game::PrintDirectionChoices() {
    cout << "\n";
    cout << "------------------------------------\n";
    cout << "Choose the direction:\n";
    for (const string& s : current_room->GetExits())
        cout << s << "\n";
    cout << "\n[0] go back\n";
    cout << "\n";
}

// not my code
void Game::PrintMap() {
    constexpr int MAP_COLUMN = 65;
    constexpr int MAP_ROW = 2;

    auto map_lines = map->GetMapLines(current_room);

    // Save current cursor position
    std::cout << "\033[s";

    // Move to where the map should start
    std::cout << "\033["
              << MAP_ROW
              << ";"
              << MAP_COLUMN
              << "H";

    std::cout << "MAP\n";

    for (const auto& line : map_lines)
    {
        std::cout << "\033["
                  << MAP_COLUMN
                  << "G"
                  << line
                  << "\n";
    }

    // Restore cursor position so the rest of the UI
    // continues normally
    std::cout << "\033[u";
}


void Game::RenderGameOver() {
    //ClearScreen();

    PrintTitle();
    player->PrintStats();
    PrintGameOver();
}

void Game::PrintGameOver() {
    cout << "\n";
    if (hasWon) {
        string string = format("CONGRATULATIONS {} YOU WON!\n", player->name);
        cout << string;
        return;
    }
    cout << "YOU DIED";
}

void Game::ShowCombatResult() {
    cout << "\n";
    cout << "------------------------------------\n";
    cout << "COMBAT RESULTS:\n";
    cout << "------------------------------------\n";
    cout << "You murdered them. Proud?\n\n";

    if (last_combat_result == nullptr) {
        cout << "ERROR, LAST COMBAT RESULT IS NULL";
        return;
    }

    const string xp = format("XP gained: {}\n", last_combat_result->xp_gained);
    cout << xp;

    if (last_combat_result->level_ups != 0) {
        // formatting, if level up is only 1, then say level, else say levels
        string plural_resolve = last_combat_result->level_ups == 1 ? "level" : "levels";
        const string lvl = format("+{} {}!\nyou are now level: {}\n", last_combat_result->level_ups, plural_resolve, player->level);
        cout << lvl;
    }

    if (last_combat_result->sanity_lost != 0) {
        const string snt = format("you lost {} sanity\n", last_combat_result->sanity_lost);
        cout << snt;
    }

    cout << "------------------------------------\n";
    cout << "Press Enter to continue...\n";
    // Clear buffer: ignores all chars up to and including the next newline
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    //cin.get();

    delete last_combat_result;
    ChangeState(GameState::Exploration);
}

void Game::Render() {
    std::cout << "\033[2J\033[H";

    PrintTitle();
    PrintRoom();
    PrintPlayer();
    PrintLogs();

    PrintMap();
}

int Game::Run() {
    bool running = true;
    while (running) {
        switch (state) {
            case GameState::Exploration:
                RunExploration();
                break;
            case GameState::Combat:
                RunCombat();
                break;
            case GameState::CombatResult:
                ShowCombatResult();
                break;
            case GameState::GameOver:
                RenderGameOver();
                running = false;
                break;
        }
    }
    return 0;
}

void Game::ChangeState(GameState newState) {
    state = newState;
}

//combat state
//creates combat session
int Game::RunCombat() {
    // get entities from room and run combat
    CombatSession(current_room->GetEnemies());
    return 0;
}

int Game::CombatSession(vector<Enemy*>& enemies) {
    CombatContext ctx(player, enemies);
    current_combat_context = &ctx;
    last_combat_result = new CombatResult();

    vector<int> exp_earned;

    while (player->isAlive() and !enemies.empty()) {
        Render();
        // get turn ordered vector
        //technically could be a smell to calculate turn order every run, but typically there will only be 3-4 entities in a room so its fine
        // note: this one reads a copy of enemies, and gets a temporary vector from that copy
        vector<Entity*> order = GetTurnOrder(enemies);

        // Player loses sanity each turn
        player->ChangeSanity(-1);
        last_combat_result->sanity_lost--;

        for ( Entity* entity : order) {
            if (!player->isAlive())
                break;

            if (!entity->isAlive())
                continue;

            // Apply regen/poison/... before turn
            entity->ApplyHealthStatusEffects();
            // Take turn also logs actions
            entity->TakeTurn(ctx);
            // Tick status effects
            entity->TickStatusEffects();
        }

        // Handling enemy death
        erase_if(enemies, [&ctx, &exp_earned, this](Enemy* e) {
            if (!e->isAlive()) {
                // Player loses sanity each kill
                this->player->ChangeSanity(-5);
                last_combat_result->sanity_lost -= 5;

                // Player gets exp each kill
                exp_earned.push_back(e->GetXPReward());

                // Enemy drops item
                string death_message = e->name + " perished and dropped: ";

                const std::vector<ItemID> drops = e->DropItem();
                for (const ItemID drop : drops) {
                    current_room->PutItem(drop);

                    // add differentiation for quantity
                    death_message += Item::IdToString(drop);
                    death_message += " ";
                }

                ctx.Log(death_message);
                Log(death_message);

                // Removing enemy object
                delete e;
                return true;
            }
            return false;
        });
    }

    //if player dead -> GameOver state
    if (!player->isAlive()) {
        ChangeState(GameState::GameOver);
    }
    //if enemies dead -> return to Exploration
    else if (enemies.empty()) {
        // Get the exp from the enemies
        last_combat_result->xp_gained = 0;
        for (int exp_value : exp_earned) {
            last_combat_result->xp_gained += exp_value;
        }
        last_combat_result->level_ups = player->GainXP(last_combat_result->xp_gained); // this function returns the amount of levels gained, and levels up the player based on the xp gained

        ChangeState(GameState::CombatResult);
    }

    current_combat_context = nullptr;
    return 0;
}

vector<Entity*> Game::GetTurnOrder(vector<Enemy*> enemies) {
    vector<Entity*> order = {player};
    order.insert(order.end(), enemies.begin(), enemies.end());
    SortBySpeed(order);

    return order;
}

void Game::SortBySpeed(vector<Entity*>& entities) {
    stable_sort(
        entities.begin(),
        entities.end(),
        [](Entity* a, Entity* b) {
            const double sa = a->GetEffectiveSpeed();
            const double sb = b->GetEffectiveSpeed();

            if (sa == sb)
                return a->type == EntityType::Player;

            return sa > sb;
        }
    );
}

//exploration state
int Game::RunExploration() {

    // If in ending room, win.
    if (current_room->GetType() == RoomType::End) {
        hasWon = true;
        ChangeState(GameState::GameOver);
        return 0;
    }
    if (!current_room->GetEnemies().empty()) {
        ChangeState(GameState::Combat);
        return 0;
    }
    //- read input
    Render();
    PrintExplorationChoices();
    //- move player OR trigger combat
    int choice;
    cin >> choice;
    cin.clear();
    cin.ignore();

    //TODO: validate input

    switch (choice) {
        case 1: {
            std::optional<Direction> dir = GetDirection();
            if (dir.has_value())
                Move(dir.value());
            break;
        }
        case 2: {
            bool inventory_open = true;
            while (inventory_open) {
                if (player->inventory.empty()) {
                    cout << "\n";
                    cout << "--------------\n";
                    cout << "Inventory:\n";
                    cout << "(empty)\n";
                    cout << "\nPress enter to go back...";
                    cin.get();
                    break;
                }
                // if use item, choose item first
                Render();
                cout << "\n";
                cout << "Select the item you want to use:";
                int item_idx = player->ChooseItem();
                if (item_idx == -1) {
                    inventory_open = false;
                    break;
                }

                // TODO: change this to a "get item name" method, that will get the item by id and give the name
                auto& item = player->inventory.at(item_idx);
                const string used_item = format("{} used {} and {}", player->name, item->ToString(), item->GetUse());
                if (player->UseItem(item_idx))
                    //cout << used_item;
                    Log(used_item);
                else
                    Log(format("Could not use item: {}", item->ToString()));
            }
            break;
        }
        case 3: {
            bool loot_open = true;
            while (loot_open) {
                if (current_room->GetItems().empty())
                    break;

                Render();
                cout << "\n";
                cout << "------------------------------------\n";
                cout << "Select the item you want to pick:\n";
                PrintItems();
                int item_idx;
                cout << "\n";
                cout << "[0] go back\n";
                cin >> item_idx;
                cin.clear();
                cin.ignore();

                if (item_idx == 0) {
                    loot_open = false;
                    //continue;
                }
                PickUpItem(item_idx-1);
            }
            break;
        }
    }
    return 0;
}

std::optional<Direction> Game::GetDirection() {
    char choice;

    PrintDirectionChoices();
    cin >> choice;
    cin.clear();
    cin.ignore();

    //TODO: validate input
    switch(toupper(choice))
    {
        case 'N':
            return Direction::North;
        case 'E':
            return Direction::East;
        case 'S':
            return Direction::South;
        case 'W':
            return Direction::West;
        default:
            return std::nullopt;
    }
}

void Game::Move(const Direction dir)
{
    Room* next = nullptr;

    switch(dir)
    {
        case Direction::North:
            next = current_room->north;
            break;
        case Direction::South:
            next = current_room->south;
            break;
        case Direction::East:
            next = current_room->east;
            break;
        case Direction::West:
            next = current_room->west;
            break;
    }

    if (next != nullptr) {
        game_log.clear();
        current_room = next;
        map->RevealRoom(current_room);
    }
}

void Game::Log(const std::string &message) {
    game_log.push_back(message);
}

void Game::PickUpItem(int index) {
    if (index < 0 || index >= current_room->GetItems().size())
        return;

    auto item = current_room->TakeItem(index);
    player->AddItem(item->id, item->quantity);
}