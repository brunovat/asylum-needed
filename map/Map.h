//
// Created by vat on 22/06/2026.
//

#ifndef ASYLUM_NEEDED_MAP_H
#define ASYLUM_NEEDED_MAP_H
#include "Room.h"
#include <unordered_set>
#include <string>


class Map {
        void GenerateMap();
        std::vector<std::pair<int, int>> GetAdjacency(std::pair<int, int> coords);
        Room* GetRoomByCoords(std::pair<int, int> coords);
        void DeleteRoom(Room* room, int index);
        void RemoveDeadEnds();
        bool RoomExists(Room* room) const;

        std::unordered_set<int> revealed_rooms;
    public:
        void ExportGraph(const std::string& filename);
        std::vector<std::pair<int, int>> room_coords;

        // TODO: change to unique_ptr
        std::vector<Room*> rooms;
        Room *start;

        void RevealRoom(Room* room);
        std::vector<std::string> GetMapLines(Room* current_room) const;

        Map();

};


#endif //ASYLUM_NEEDED_MAP_H
