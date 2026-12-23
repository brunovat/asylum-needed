//
// Created by vat on 22/06/2026.
//

#include "Map.h"

#include <iostream>
#include <ostream>
#include <bits/stdc++.h>
#include <fstream>
#include <set>

int MAX_LEVELS = 3;
int ROOM_COUNT = 1;
int MAX_SPECIAL_ROOMS = 3;


Map::Map() {
    //generate map
    start = new Room(1, RoomType::Start, 1, 0,0);
    rooms.push_back(start);
    room_coords.emplace_back(start->GetCoords());
    GenerateMap();
    ExportGraph("map.dot");
}

void Map::GenerateMap() {
    ROOM_COUNT = 1;
    std::cout << "Generating map..." << "\n";

    // set up random
    std::random_device rd;
    std::mt19937 gen(rd());

    // define interval
    std::uniform_int_distribution<> num_room_distrib(5, 7);

    // Get index to optimize search for treasure room candidates
    int treasure_room_innit_idx;

    // Set starting stats
    int current_level = 1;

    // Create starting room
    Room* current_start = start;
    std::cout << "Starting room created..." << "\n";

    // Create levels
    while (current_level <= MAX_LEVELS) {
        // Roll number of rooms (between 5-7)
        auto num_rooms = num_room_distrib(gen);
        std::cout << "Deciding how many rooms to make..." << "\n";

        // // Debug printing
        // std::cout << "\n========================================\n";
        // std::cout << "STARTING LEVEL " << current_level << "\n";
        // std::cout << "Current start room: #" << current_start->room_number
        //           << " @ (" << current_start->GetCoords().first
        //           << "," << current_start->GetCoords().second << ")\n";
        //
        // auto idx = std::ranges::find(rooms, current_start);
        // std::cout << "Index in rooms vector: "
        //           << (idx - rooms.begin())
        //           << " / " << rooms.size() << "\n";
        // std::cout << "========================================\n";
        // // End of debug printing

        for (int i = 1; i <= num_rooms; i++) {
            // Get index lower bound for room generation
            auto idx = std::ranges::find(rooms, current_start);
            int index = idx - rooms.begin();

            // Get random room of rooms vector
            std::uniform_int_distribution<> coords_distrib(index, rooms.size() - 1);
            auto random_room = coords_distrib(gen);

            // Set random room as parent
            Room* parent_room = rooms[random_room];

            // // Debug printing
            // std::cout << "\nParent chosen:\n";
            // std::cout << "  vector index = " << random_room << "\n";
            // std::cout << "  room #" << parent_room->room_number << "\n";
            // std::cout << "  coords (" << parent_room->GetCoords().first
            //           << "," << parent_room->GetCoords().second << ")\n";
            // std::cout << "  type = ";
            //
            // switch(parent_room->GetType())
            // {
            //     case RoomType::Start:    std::cout << "Start"; break;
            //     case RoomType::Normal:   std::cout << "Normal"; break;
            //     case RoomType::Boss:     std::cout << "Boss"; break;
            //     case RoomType::Treasure: std::cout << "Treasure"; break;
            //     case RoomType::Lore:     std::cout << "Lore"; break;
            //     case RoomType::End:      std::cout << "End"; break;
            // }

            // std::cout << "\n";
            // // End of debug printing

            std::pair<int,int> parent_coords = parent_room->GetCoords();

            // Get empty adjacency of parent room
            std::vector<Direction> free_directions = parent_room->GetFreeDirections();

            // Guard
            if (free_directions.empty()) {
                // std::cout << "FREE DIRECTIONS IS EMPTY, RETRYING..." << "\n";
                i--;
                continue;
            }

            // Choose a random direction
            std::uniform_int_distribution<> directions_distrib(0, free_directions.size()-1);
            auto random_direction = directions_distrib(gen);

            Direction direction = free_directions[random_direction];

            // Get coords for new room
            auto new_coords = parent_coords;
            switch (direction) {
                case Direction::North:
                    new_coords.second++;
                    break;
                case Direction::South:
                    new_coords.second--;
                    break;
                case Direction::East:
                    new_coords.first++;
                    break;
                case Direction::West:
                    new_coords.first--;
                    break;
            }

            // Check if already exists
            if (GetRoomByCoords(new_coords) != nullptr) {
                // std::cout << "ROOM ALREADY EXISTS RETRYING..." << "\n";
                i--;
                continue;
            }

            // Create new room
            // std::cout << "Generating room: "<< ROOM_COUNT+i << " at: " << new_coords.first << "," << new_coords.second << "\n";
            Room* new_room;
            if (i == num_rooms) {
                // std::cout << "Spawning boss room..." << "\n";

                // Guarantee it's to the north
                if (direction != Direction::North) {
                    // std::cout << "DIRECTION IS NOT NORTH, RETRYING..." << "\n";
                    i--;
                    continue;
                }

                BossType boss;

                boss = BossType::HeadNurse;
                // switch (current_level) {
                //     case 1:
                //         boss = BossType::HeadNurse;
                //         break;
                //     case 2:
                //         boss = BossType::ChiefTherapist;
                //         break;
                //     case 3:
                //         boss = BossType::Warden;
                //         break;
                //     default:
                //         boss = BossType::HeadNurse;
                //         break;// TODO: Maybe change to GetRandomBossType, so that an infinite mode is possible
                // }
                new_room = new Room(ROOM_COUNT+i, RoomType::Boss,current_level, new_coords.first, new_coords.second, boss);
                current_start = new_room;

                // // Debug printing
                // std::cout << "\n>>> NEW LEVEL START SET <<<\n";
                // std::cout << "Boss room #" << current_start->room_number
                //           << " @ (" << current_start->GetCoords().first
                //           << "," << current_start->GetCoords().second << ")\n";
                // // End of debug printing
            }
            else {
                new_room = new Room(ROOM_COUNT+i, RoomType::Normal,current_level, new_coords.first, new_coords.second);
            }

            // std::cout << "Connecting rooms: "<< parent_room->room_number << " <-> " << new_room->room_number << "\n";

            Room::ConnectRooms(parent_room, new_room);

            // Register new room
            rooms.push_back(new_room);
            room_coords.emplace_back(new_coords);
        }
        ROOM_COUNT += num_rooms;
        current_level++;
        if (current_level == 2) {
            treasure_room_innit_idx = ROOM_COUNT - 1;
        }
    }

    // // Debug printing
    // std::cout << "\n=========== FINAL ROOM LIST ===========\n";
    //
    // for (Room* room : rooms)
    // {
    //     std::cout << "#" << room->room_number
    //               << " ("
    //               << room->GetCoords().first << ","
    //               << room->GetCoords().second << ") ";
    //
    //     switch(room->GetType())
    //     {
    //         case RoomType::Start:    std::cout << "Start"; break;
    //         case RoomType::Normal:   std::cout << "Normal"; break;
    //         case RoomType::Boss:     std::cout << "Boss"; break;
    //         case RoomType::Treasure: std::cout << "Treasure"; break;
    //         case RoomType::Lore:     std::cout << "Lore"; break;
    //         case RoomType::End:      std::cout << "End"; break;
    //     }
    //
    //     std::cout << "\n";
    // }
    //
    // std::cout << "=======================================\n";
    // // End of debug printing

    std::pair<int,int> end_room_coords = {current_start->GetCoords().first, current_start->GetCoords().second+1};

    // Check if already exists
    if (auto aux = GetRoomByCoords(end_room_coords); aux != nullptr) {
        // std::cout << "END ROOM COORDS OCCUPIED, REMOVING..." << "\n";
        // find room index
        auto it = std::find(rooms.begin(), rooms.end(), aux);

        // delete room cleanly
        DeleteRoom(aux, static_cast<int>(std::distance(rooms.begin(), it)));
    }
    Room* end_room = new Room(ROOM_COUNT+2, RoomType::End,current_level, end_room_coords.first, end_room_coords.second);
    Room::ConnectRooms(current_start, end_room);
    rooms.push_back(end_room);
    room_coords.emplace_back(end_room->GetCoords());
    ROOM_COUNT++;

    // Connect adjacent rooms
    for (auto coords : room_coords) {
        auto current_room = GetRoomByCoords(coords);

        std::uniform_int_distribution<> connection_chance(0, 1);

        std::vector<std::pair<int, int>> adjacency = GetAdjacency(coords);

        for (auto adj : adjacency) {
            auto next_room = GetRoomByCoords(adj);
            // To connect or not to connect, that is the question
            // 50% chance
            if (next_room->GetType() == RoomType::Normal && current_room->GetType() == RoomType::Normal && current_room->GetLevel() == next_room->GetLevel()) {
                if (connection_chance(gen)) {
                    Room::ConnectRooms(current_room, next_room);
                }
            }
        }
    }

    // Check graph to add treasure rooms
    int special_room_count = 0;
    for (int i = treasure_room_innit_idx; i < room_coords.size(); i++) {
        if (special_room_count == MAX_SPECIAL_ROOMS) {
            break;
        }
        auto room = rooms[i];
        // std::cout << "TRYING TO MAKE SPECIAL ROOMS..." << "\n";
        // std::cout << "ROOM: "<< room->room_number << "\n";

        if (Room::CanBeSpecialRoom(room)) {
            // std::cout << "THIS ROOM CAN BE A SPECIAL ROOM..." << "\n";
            // To turn or not to turn, that is the question
            // 1/5 chance to spawn
            std::uniform_int_distribution<> turn_chance(1, 5);
            if (turn_chance(gen)) {
                // std::cout << "MAKING A SPECIAL ROOM!!..." << "\n";
                auto special_type = Room::GetRandomSpecialType();
                room->ChangeRoomType(special_type);
                // std::cout << "MADE SPECIAL ROOM..." << "\n";
                special_room_count++;
            }
        }
    }

    // Optional generation pass
    // RemoveDeadEnds();
}

std::vector<std::pair<int, int>> Map::GetAdjacency(std::pair<int, int> coords) {
    int x = coords.first;
    int y = coords.second;
    std::vector<std::pair<int, int>> possible_adjacency = {{x+1,y}, {x-1,y}, {x,y+1}, {x,y-1}};
    std::vector<std::pair<int, int>> adjacency;

    for (auto adj : possible_adjacency) {
        int cnt = std::count(room_coords.begin(), room_coords.end(), adj);
        // Check if the target value was found
        if (cnt > 0)
            adjacency.push_back(adj);
    }
    return adjacency;
}

Room* Map::GetRoomByCoords(std::pair<int, int> coords) {
    for (auto room : rooms) {
        if (room->GetCoords() == coords) {
            return room;
        }
    }
    return nullptr;
}

void Map::DeleteRoom(Room *room, int index) {
    if (room->north != nullptr) {
        room->north->south = nullptr;
    } else if (room->south != nullptr) {
        room->south->north = nullptr;
    } else if (room->east != nullptr) {
        room->east->west = nullptr;
    } else {
        room->west->east = nullptr;
    }

    // Remove the element at index
    rooms.erase(rooms.begin() + index);

    delete room;
}

void Map::ExportGraph(const std::string& filename)
{
    std::ofstream out(filename);

    if (!out.is_open())
        return;

    out << "graph Map {\n";
    out << "layout=neato;\n";
    out << "overlap=false;\n";
    out << "splines=true;\n";
    out << "node [shape=circle, fixedsize=true, width=0.7, fontsize=10];\n\n";

    // ---------- Nodes ----------
    for (Room* room : rooms)
    {
        auto [x, y] = room->GetCoords();
        auto level = room->GetLevel();

        std::string color = "white";

        switch (room->GetType())
        {
            case RoomType::Start:
                color = "green";
                break;

            case RoomType::Boss:
                color = "red";
                break;

            case RoomType::Treasure:
                color = "gold";
                break;

            case RoomType::Lore:
                color = "lightskyblue";
                break;

            case RoomType::End:
                color = "purple";
                break;

            default:
                break;
        }

        out << room->room_number
            << " ["
            << "label=\""
            << room->room_number
            << "\\n("
            << x << ", " << y
            << ")\""
            << ", style=filled"
            << ", fillcolor=" << color
            << ", pos=\"" << x << "," << y << "!\""
            << "];\n";
    }

    out << "\n";

    // ---------- Edges ----------
    std::set<std::pair<int,int>> drawn;
    int ghostCounter = 0;

    for (Room* room : rooms)
    {
        auto connect = [&](Room* other, const std::string& direction)
        {
            if (!other)
                return;

            // Pointer points to a room that no longer exists
            if (!RoomExists(other))
            {
                std::string ghost = "ghost_" + std::to_string(++ghostCounter);

                out << ghost
                    << " [label=\"Dangling\\n"
                    << direction
                    << "\", shape=box, color=red, fontcolor=red, style=dashed];\n";

                out << room->room_number
                    << " -- "
                    << ghost
                    << " [color=red, style=dashed];\n";

                return;
            }

            int a = room->room_number;
            int b = other->room_number;

            if (a > b)
                std::swap(a, b);

            if (drawn.insert({a, b}).second)
                out << a << " -- " << b << ";\n";
        };

        connect(room->north, "N");
        connect(room->south, "S");
        connect(room->east,  "E");
        connect(room->west,  "W");
    }

    out << "}\n";
}

void Map::RemoveDeadEnds() {
    // set up random
    std::random_device rd;
    std::mt19937 gen(rd());

    // Check for dead ends and remove them or connect them
    for (size_t i = 0; i < rooms.size(); ) {
        Room* room = rooms[i]; // Access by index

        if (room->GetType() == RoomType::Normal) {
            if (Room::IsDeadEnd(room)) {
                std::uniform_int_distribution<> connection_chance(0, 1);
                std::vector<std::pair<int, int>> adjacency = GetAdjacency(room->GetCoords());

                bool connected = false;
                for (auto adj : adjacency) {
                    auto next_room = GetRoomByCoords(adj);
                    // To connect or not to connect, that is the question
                    // 50% chance
                    if (next_room->GetType() == RoomType::Normal && room->GetType() == RoomType::Normal && room->GetLevel() == next_room->GetLevel()) {
                        if (connection_chance(gen)) {
                            Room::ConnectRooms(room, next_room);
                            connected = true;
                        }
                    }
                }

                // Check again if it's still a dead end after attempts
                // TODO: remove the room from the others that point to it and delete it
                if (!connected) {
                    DeleteRoom(room, i);
                    // The next element has shifted into position 'i',
                    // so we need to check it in the next iteration.
                    continue;
                }
            }
        }
        // Only increment if we did NOT erase the element
        i++;
    }
}

bool Map::RoomExists(Room* room) const {
    return std::find(rooms.begin(), rooms.end(), room) != rooms.end();
}

// not my code
void Map::RevealRoom(Room* room) {
    if (room != nullptr)
        revealed_rooms.insert(room->room_number);
}

// not my code
std::vector<std::string> Map::GetMapLines(Room* current_room) const {
    // --------------------------------------------------
    // Helpers
    // --------------------------------------------------

    auto is_revealed = [&](Room* room)
    {
        return revealed_rooms.contains(room->room_number);
    };

    auto has_revealed_neighbor = [&](Room* room)
    {
        Room* neighbors[] = {
            room->north,
            room->south,
            room->east,
            room->west
        };

        for (Room* neighbor : neighbors)
        {
            if (neighbor != nullptr && is_revealed(neighbor))
                return true;
        }

        return false;
    };

    // A room is visible if:
    // - it belongs to the level the player is currently on
    //   (levels reset the map instead of it growing forever;
    //   stepping back into an earlier level's rooms shows that
    //   level's map again since it's still marked revealed)
    // - AND the player has visited it
    // - OR it is a boss room adjacent to explored territory
    auto is_visible = [&](Room* room)
    {
        if (room->GetLevel() != current_room->GetLevel())
            return false;

        if (is_revealed(room))
            return true;

        if (room->GetType() == RoomType::Boss &&
            has_revealed_neighbor(room))
            return true;

        return false;
    };


    // --------------------------------------------------
    // Find visible map bounds
    // --------------------------------------------------

    int min_x = 0;
    int max_x = 0;
    int min_y = 0;
    int max_y = 0;

    bool first_room = true;

    for (Room* room : rooms)
    {
        if (!is_visible(room))
            continue;

        auto [x, y] = room->GetCoords();

        if (first_room)
        {
            min_x = max_x = x;
            min_y = max_y = y;
            first_room = false;
        }
        else
        {
            min_x = std::min(min_x, x);
            max_x = std::max(max_x, x);
            min_y = std::min(min_y, y);
            max_y = std::max(max_y, y);
        }
    }

    if (first_room)
        return {};


    // --------------------------------------------------
    // Map sizing
    //
    // Room:
    //
    //  ▓▓▓▓▓
    //  ▓   ▓
    //  ▓ @ ▓
    //  ▓   ▓
    //  ▓▓▓▓▓
    //
    // Extra space exists between rooms for corridors.
    // --------------------------------------------------

    constexpr int ROOM_WIDTH = 5;
    constexpr int ROOM_HEIGHT = 5;

    constexpr int GAP_X = 4;
    constexpr int GAP_Y = 3;

    constexpr int STEP_X = ROOM_WIDTH + GAP_X;
    constexpr int STEP_Y = ROOM_HEIGHT + GAP_Y;

    constexpr int PADDING = 2;

    int width =
        (max_x - min_x + 1) * STEP_X
        - GAP_X
        + PADDING * 2;

    int height =
        (max_y - min_y + 1) * STEP_Y
        - GAP_Y
        + PADDING * 2;


    // --------------------------------------------------
    // Internal canvas
    //
    // We use '#' internally instead of directly storing
    // UTF-8 ▓ characters. At the end, # becomes ▓.
    // --------------------------------------------------

    std::vector<std::string> canvas(
        height,
        std::string(width, ' ')
    );


    auto room_position = [&](Room* room)
    {
        auto [x, y] = room->GetCoords();

        int screen_x =
            PADDING + (x - min_x) * STEP_X;

        // Higher world Y should appear higher on screen
        int screen_y =
            PADDING + (max_y - y) * STEP_Y;

        return std::pair<int, int>{
            screen_x,
            screen_y
        };
    };


    // --------------------------------------------------
    // Draw room boxes
    // --------------------------------------------------

    for (Room* room : rooms)
    {
        if (!is_visible(room))
            continue;

        auto [px, py] = room_position(room);

        // Top and bottom walls
        for (int x = 0; x < ROOM_WIDTH; x++)
        {
            canvas[py][px + x] = '#';
            canvas[py + ROOM_HEIGHT - 1][px + x] = '#';
        }

        // Left and right walls
        for (int y = 0; y < ROOM_HEIGHT; y++)
        {
            canvas[py + y][px] = '#';
            canvas[py + y][px + ROOM_WIDTH - 1] = '#';
        }


        // --------------------------------------------------
        // Open exits
        //
        // Even if the destination room is still hidden,
        // the opening exists because the player knows there
        // is an exit in that direction. Mark it with a lead
        // character instead of leaving it blank so it reads
        // as "corridor" rather than "nothing here".
        // --------------------------------------------------

        if (room->north != nullptr)
            canvas[py][px + 2] = '.';

        if (room->south != nullptr)
            canvas[py + 4][px + 2] = '.';

        if (room->east != nullptr)
            canvas[py + 2][px + 4] = '.';

        if (room->west != nullptr)
            canvas[py + 2][px] = '.';


        // --------------------------------------------------
        // Room symbol
        // --------------------------------------------------

        char symbol = ' ';

        if (room == current_room)
        {
            symbol = '@';
        }
        else
        {
            switch (room->GetType())
            {
                case RoomType::Boss:
                    symbol = 'B';
                    break;

                case RoomType::Treasure:
                    symbol = 'T';
                    break;

                case RoomType::Lore:
                    symbol = 'L';
                    break;

                case RoomType::Start:
                    symbol = 'S';
                    break;

                case RoomType::End:
                    symbol = 'E';
                    break;

                default:
                    break;
            }
        }

        canvas[py + 2][px + 2] = symbol;
    }


    // --------------------------------------------------
    // Draw corridors
    //
    // Only draw corridors when BOTH rooms are visible.
    // We only draw east and north connections so every
    // corridor gets drawn once.
    // --------------------------------------------------

    for (Room* room : rooms)
    {
        if (!is_visible(room))
            continue;

        auto [px, py] = room_position(room);


        // ------------------------------
        // East corridor
        // ------------------------------

        if (room->east != nullptr &&
            is_visible(room->east))
        {
            auto [other_x, other_y] =
                room_position(room->east);

            int corridor_start = px + ROOM_WIDTH;
            int corridor_end = other_x;

            // Corridor top/bottom walls
            for (int x = corridor_start; x < corridor_end; x++)
            {
                canvas[py + 1][x] = '#';
                canvas[py + 3][x] = '#';

                // Lead marking the walkable path through
                // the corridor
                canvas[py + 2][x] = '.';
            }
        }


        // ------------------------------
        // North corridor
        // ------------------------------

        if (room->north != nullptr &&
            is_visible(room->north))
        {
            auto [other_x, other_y] =
                room_position(room->north);

            int corridor_start = other_y + ROOM_HEIGHT;
            int corridor_end = py;

            // Corridor left/right walls
            for (int y = corridor_start; y < corridor_end; y++)
            {
                canvas[y][px + 1] = '#';
                canvas[y][px + 3] = '#';

                // Lead marking the walkable path through
                // the corridor
                canvas[y][px + 2] = '.';
            }
        }
    }


    // --------------------------------------------------
    // Convert internal # walls into actual ▓ blocks.
    // This requires the console output code page to be
    // UTF-8 (set once at startup in main.cpp) or these
    // will render as mojibake.
    // --------------------------------------------------

    std::vector<std::string> result;

    for (const std::string& line : canvas)
    {
        std::string converted;

        for (char character : line)
        {
            if (character == '#')
                converted += "▓";
            else
                converted += character;
        }

        // Remove unnecessary trailing spaces
        while (!converted.empty() &&
               converted.back() == ' ')
        {
            converted.pop_back();
        }

        result.push_back(converted);
    }

    return result;
}