#pragma once

#include <SFML/Graphics.hpp>
#include "GLOBALS.h"
#include "CHUNKS.h"


struct ENTITY{
	STATIC_BLOCK block;
	bool IS_LOOPING=false;
	bool touched_player1_bottom=false;
	bool touched_player2_bottom=false;
	bool is_entity_allowed_to_move=false;
	bool was_entity_allowed_to_move_in_previous_tick=false;
	int current_target=0;
	sf::Vector2f cur_speed{0.f,0.f};
	sf::Vector2f actual_speed{0.f,0.f};
	std::vector<sf::Vector2f> coords;
	sf::Vector2f current_coordinates{0.f,0.f};

	void SETUP(bool setup_looping,std::vector<sf::Vector2f> setup_coords);

	void UPDATE_IS_ENTITY_ALLOWED_TO_MOVE(std::unordered_map<int,bool>& indexes_pressed);

	void UPDATE_TARGETS();

	void SWITCH_TARGETS();

	void MOVEX();

	void MOVEY();

};