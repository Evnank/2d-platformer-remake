#include "ENTITY.h"

void ENTITY::SETUP(bool setup_looping,std::vector<sf::Vector2f> setup_coords){
		coords.clear();
		IS_LOOPING=setup_looping;
		current_coordinates=setup_coords[0];
		coords=setup_coords;
		cur_speed={0.f,0.f};
	}

void ENTITY::UPDATE_IS_ENTITY_ALLOWED_TO_MOVE(std::unordered_map<int,bool>& indexes_pressed){
		is_entity_allowed_to_move=(indexes_pressed[block.index]);
		if (is_entity_allowed_to_move || !IS_LOOPING){
			cur_speed=actual_speed;
		} else {
			cur_speed={0.f,0.f};
		}
		if (was_entity_allowed_to_move_in_previous_tick!=is_entity_allowed_to_move && !IS_LOOPING){
			SWITCH_TARGETS();
			actual_speed=(coords[current_target]-current_coordinates).normalized();
		}
		was_entity_allowed_to_move_in_previous_tick=is_entity_allowed_to_move;
	}

void ENTITY::UPDATE_TARGETS(){
		if ((coords[current_target]-current_coordinates).dot(actual_speed)<=0){
			current_coordinates=coords[current_target];
			SWITCH_TARGETS();
			if ((coords[current_target]-current_coordinates).lengthSquared()!=0){
				actual_speed=(coords[current_target]-current_coordinates).normalized();
			} else {actual_speed={0.f,0.f};}
		}
		if (is_entity_allowed_to_move){
			cur_speed=actual_speed;
		} else {
			cur_speed={0.f,0.f};
		}
	}

	void ENTITY::SWITCH_TARGETS(){
		if (IS_LOOPING){
			if (is_entity_allowed_to_move){
				current_target=(current_target+1)%coords.size();
			} else {
				current_target=(current_target+1+coords.size())%coords.size();
			}
		} else{
			if (is_entity_allowed_to_move){
				current_target=std::min(current_target+1,int(coords.size()-1));
			} else {
				current_target=std::max(current_target-1,0);
			}
		}
	}

void ENTITY::MOVEX(){
		current_coordinates.x+=cur_speed.x*CONSTANTS_GLOBAL.ENTITY_SPEED;
	}

void ENTITY::MOVEY(){
		current_coordinates.y+=cur_speed.y*CONSTANTS_GLOBAL.ENTITY_SPEED;
	}