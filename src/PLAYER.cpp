#include "PLAYER.h"
#include <cmath>


void PLAYER::SETUP(int ind){
		velocity.x=0;velocity.y=0;
		coords.x=0;coords.y=0;
		index=ind;
		if (index==0){coords.x=128;}
		died=false;
	}

	void PLAYER::DRAW(sf::RenderWindow& window){
		sf::VertexArray cur_vertex_array(sf::PrimitiveType::Triangles,6);
		float left=coords.x;
		float up=coords.y;
		float right=coords.x+size.x;
		float down=coords.y+size.y;

		float tex_move_x=0;
		float tex_move_y=texsize.y*animation_side;
			tex_move_x=texsize.x*animation_frame;
		

		sf::Color color=sf::Color::White;
		
		cur_vertex_array.append(sf::Vertex({left,up},color,{0.f+tex_move_x,0.f+tex_move_y}));
		cur_vertex_array.append(sf::Vertex({right,up},color,{texsize.x+tex_move_x,0.f+tex_move_y}));
		cur_vertex_array.append(sf::Vertex({left,down},color,{0.f+tex_move_x,texsize.y+tex_move_y}));

		cur_vertex_array.append(sf::Vertex({left,down},color,{0.f+tex_move_x,texsize.y+tex_move_y}));
		cur_vertex_array.append(sf::Vertex({right,up},color,{texsize.x+tex_move_x,0.f+tex_move_y}));
		cur_vertex_array.append(sf::Vertex({right,down},color,{texsize.x+tex_move_x,texsize.y+tex_move_y}));

		if (animation_goes){
			if (index==0){
				window.draw(cur_vertex_array,sf::RenderStates(&GLOBAL_ASSETS.player_blue_walk_animation));
			} else {window.draw(cur_vertex_array,sf::RenderStates(&GLOBAL_ASSETS.player_red_walk_animation));}
			
		} else if (excited_animation){
			if (index==0){
				window.draw(cur_vertex_array,sf::RenderStates(&GLOBAL_ASSETS.player_blue_excited_animation));
			} else {window.draw(cur_vertex_array,sf::RenderStates(&GLOBAL_ASSETS.player_red_excited_animation));}
		} else {
			if (index==0){
				window.draw(cur_vertex_array,sf::RenderStates(&GLOBAL_ASSETS.player_blue_static));
			} else {window.draw(cur_vertex_array,sf::RenderStates(&GLOBAL_ASSETS.player_red_static));}
		}
		
	}

	void PLAYER::UPDATE(INPUT& input,std::unordered_map<std::pair<int,int>,GAME_CHUNK,PairHash>& game_chunks,std::vector<ENTITY>& entities,bool flight,SETTINGS& settings){
		UPDATE_VELOCITY(input,flight);
		MOVE(game_chunks,entities);
		UPDATE_TELEPORTATION(input,settings);
	}

	void PLAYER::UPDATE_TELEPORTATION(INPUT& input,SETTINGS& settings){
		if (!settings.EDITOR_ON_BUTTON){return;}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LAlt)){
			if (index==0 && input.Mouse1_release || index==1 && input.Mouse2_release){
				coords=input.mouse_true_coords-sf::Vector2f{16.f,24.f};
			}
		}
	}

	void PLAYER::UPDATE_VELOCITY(INPUT& input,bool flight_mode){
		VELOCITY_SIDE(input,flight_mode);
		GRAVITY(input,flight_mode);
		JUMP(input,flight_mode);
		
	}

	void PLAYER::MOVE(std::unordered_map<std::pair<int,int>,GAME_CHUNK,PairHash>& game_chunks,std::vector<ENTITY>& entities){
		coords.x+=velocity.x;
		is_in_water_or_lava=false;
		RESOLVE_COLLISION_X(game_chunks);
		for (auto& cur_entity:entities){
			RESOLVE_COLLISION_X_ENTITY(cur_entity);
		}	
		coords.y+=velocity.y;
		is_standing=false;
		RESOLVE_COLLISION_Y(game_chunks);
		for (auto& cur_entity:entities){
			RESOLVE_COLLISION_Y_ENTITY(cur_entity);
		}	
	}

	void PLAYER::RESOLVE_COLLISION_X(std::unordered_map<std::pair<int,int>,GAME_CHUNK,PairHash>& game_chunks){
		int c_size=CONSTANTS_GLOBAL.CHUNK_SIZE;
		int b_size=CONSTANTS_GLOBAL.BLOCK_SIZE;
		sf::FloatRect player_rect{coords,size};
		int startx=std::floor(coords.x/b_size);
		int starty=std::floor(coords.y/b_size);
		for (int x=startx-1;x<=startx+1;x++){
			for (int y=starty-1;y<=starty+1;y++){
				int cur_chunkx=std::floor(float(x)/c_size);
				int cur_chunky=std::floor(float(y)/c_size);
				int curx_inside=x-cur_chunkx*c_size;
				int cury_inside=y-cur_chunky*c_size;
				if (game_chunks.find({cur_chunkx,cur_chunky})==game_chunks.end()){continue;}
				GAME_CHUNK& cur_chunk=game_chunks[{cur_chunkx,cur_chunky}];
				STATIC_BLOCK& cur_block=cur_chunk.chunk_blocks[curx_inside+cury_inside*c_size];
				sf::FloatRect block_rect{{float(x*b_size),float(y*b_size)},{float(b_size),float(b_size)}};
				if (player_rect.findIntersection(block_rect)){
					switch (cur_block.type){

						case BLOCK_TYPE::WALL:
							if (coords.x<x*b_size){
								coords.x=x*b_size-size.x;
							} else {
								coords.x=(x+1)*b_size;
							}
								velocity.x=0;
							break;

						case BLOCK_TYPE::WATER:
							is_in_water_or_lava=true;
							if (index==1){died=true;}
							break;

						case BLOCK_TYPE::LAVA:
							is_in_water_or_lava=true;
							if (index==0){died=true;}
							break;

						case BLOCK_TYPE::BOOSTER:
							if (coords.x<x*b_size){
								coords.x=x*b_size-size.x;
							} else {
								coords.x=(x+1)*b_size;
							}
								velocity.x=0;
								BOOSTER_INTERACTION(cur_block);
							break;

						
						default:
							break;
					}
				}
			}
		}

	}

	void PLAYER::RESOLVE_COLLISION_Y(std::unordered_map<std::pair<int,int>,GAME_CHUNK,PairHash>& game_chunks){
		int c_size=CONSTANTS_GLOBAL.CHUNK_SIZE;
		int b_size=CONSTANTS_GLOBAL.BLOCK_SIZE;
		sf::FloatRect player_rect{coords,size};
		int startx=std::floor(coords.x/b_size);
		int starty=std::floor(coords.y/b_size);
		for (int x=startx-1;x<=startx+1;x++){
			for (int y=starty-1;y<=starty+1;y++){
				int cur_chunkx=std::floor(float(x)/c_size);
				int cur_chunky=std::floor(float(y)/c_size);
				int curx_inside=x-cur_chunkx*c_size;
				int cury_inside=y-cur_chunky*c_size;
				if (game_chunks.find({cur_chunkx,cur_chunky})==game_chunks.end()){continue;}
				GAME_CHUNK& cur_chunk=game_chunks[{cur_chunkx,cur_chunky}];
				STATIC_BLOCK& cur_block=cur_chunk.chunk_blocks[curx_inside+cury_inside*c_size];
				sf::FloatRect block_rect{{float(x*b_size),float(y*b_size)},{float(b_size),float(b_size)}};
				if (player_rect.findIntersection(block_rect)){
					switch (cur_block.type){

						case BLOCK_TYPE::WALL:
							if (coords.y<y*b_size){
								coords.y=y*b_size-size.y;
								is_standing=true;
								is_in_water_or_lava=false;
							} else {
								coords.y=(y+1)*b_size;
							}
								velocity.y=0;
								
							break;

						case BLOCK_TYPE::WATER:
							is_in_water_or_lava=true;
							if (index==1){died=true;}
							break;

						case BLOCK_TYPE::LAVA:
							is_in_water_or_lava=true;
							if (index==0){died=true;}
							break;
						
						
						case BLOCK_TYPE::BOOSTER:
							if (coords.y<y*b_size){
								coords.y=y*b_size-size.y;
								is_standing=true;
								is_in_water_or_lava=false;
							} else {
								coords.y=(y+1)*b_size;
							}
								velocity.y=0;
								BOOSTER_INTERACTION(cur_block);
							break;


						default:
							break;
					}
				}
			}
		}
	}

	void PLAYER::RESOLVE_COLLISION_X_ENTITY(ENTITY& cur_entity){
			int b_size=CONSTANTS_GLOBAL.BLOCK_SIZE;
			sf::FloatRect player_rect{coords,size};
			sf::FloatRect entity_rect{cur_entity.current_coordinates+sf::Vector2f{0,0.1},sf::Vector2f{float(b_size),float(b_size)}-sf::Vector2f{0,0.2}};
			STATIC_BLOCK& cur_block=cur_entity.block;
			if (player_rect.findIntersection(entity_rect)){
					switch (cur_block.type){

						case BLOCK_TYPE::WALL:
							if (coords.x<cur_entity.current_coordinates.x){
								coords.x=cur_entity.current_coordinates.x-size.x;
							} else {
								coords.x=cur_entity.current_coordinates.x+b_size;
							}
								velocity.x=cur_entity.cur_speed.x;
							break;

						case BLOCK_TYPE::WATER:
							is_in_water_or_lava=true;
							if (index==1){died=true;}
							break;

						case BLOCK_TYPE::LAVA:
							is_in_water_or_lava=true;
							if (index==0){died=true;}
							break;

						case BLOCK_TYPE::BOOSTER:
							if (coords.x<cur_entity.current_coordinates.x){
								coords.x=cur_entity.current_coordinates.x-size.x;
							} else {
								coords.x=cur_entity.current_coordinates.x+b_size;
							}
								velocity.x=cur_entity.cur_speed.x;
								BOOSTER_INTERACTION(cur_block);
							break;

						
						default:
							break;
					}
				}
	}

	void PLAYER::RESOLVE_COLLISION_Y_ENTITY(ENTITY& cur_entity){
		int b_size=CONSTANTS_GLOBAL.BLOCK_SIZE;
			sf::FloatRect player_rect{coords,size};
			if (index==0){cur_entity.touched_player1_bottom=false;} else {cur_entity.touched_player2_bottom=false;}
			sf::FloatRect entity_rect{cur_entity.current_coordinates+sf::Vector2f{0,0.1},sf::Vector2f{float(b_size),float(b_size)}-sf::Vector2f{0,0.2}};
			STATIC_BLOCK& cur_block=cur_entity.block;
			if (player_rect.findIntersection(entity_rect)){
					switch (cur_block.type){

						case BLOCK_TYPE::WALL:
							if (coords.y<cur_entity.current_coordinates.y){
								coords.y=cur_entity.current_coordinates.y-size.y;
								is_standing=true;
								if (index==0){cur_entity.touched_player1_bottom=true;} else {cur_entity.touched_player2_bottom=true;}
							} else {
								coords.y=cur_entity.current_coordinates.y+b_size;
							}
								velocity.y=cur_entity.cur_speed.y;
							break;
						case BLOCK_TYPE::WATER:
						if (is_standing){break;}
							is_in_water_or_lava=true;
							if (index==1){died=true;}
							break;

						case BLOCK_TYPE::LAVA:
							if (is_standing){break;}
							is_in_water_or_lava=true;
							if (index==0){died=true;}
							break;
						
						case BLOCK_TYPE::BOOSTER:
							if (coords.y<cur_entity.current_coordinates.y){
								coords.y=cur_entity.current_coordinates.y-size.y;
								is_standing=true;
								if (index==0){cur_entity.touched_player1_bottom=true;} else {cur_entity.touched_player2_bottom=true;}
							} else {
								coords.y=cur_entity.current_coordinates.y+b_size;
							}
								velocity.y=cur_entity.cur_speed.y;
								BOOSTER_INTERACTION(cur_block);
							break;
						
						default:
							break;
					}
				}
	}

	void PLAYER::BOOSTER_INTERACTION(STATIC_BLOCK& cur_block){
		if (cur_block.hor_boost>0){
			if (velocity.x<cur_block.hor_boost){
				velocity.x+=cur_block.hor_boost;
				if (velocity.x>cur_block.hor_boost){velocity.x=cur_block.hor_boost;}
			}
		} else {
			if (velocity.x>cur_block.hor_boost){
				velocity.x+=cur_block.hor_boost;
				if (velocity.x<cur_block.hor_boost){velocity.x=cur_block.hor_boost;}
			}
		}

		if (cur_block.ver_boost>0){
			if (velocity.y<cur_block.ver_boost){
				velocity.y+=cur_block.ver_boost;
				if (velocity.y>cur_block.ver_boost){velocity.y=cur_block.ver_boost;}
			}
		} else {
			if (velocity.y>cur_block.ver_boost){
				velocity.y+=cur_block.ver_boost;
				if (velocity.y<cur_block.ver_boost){velocity.y=cur_block.ver_boost;}
			}
		}
	}


	void PLAYER::CHECK_IF_NEAR_WATER_OR_LAVA(std::unordered_map<std::pair<int,int>,GAME_CHUNK,PairHash>& game_chunks,std::vector<ENTITY>& entities){
		excited_animation=false;
		int c_size=CONSTANTS_GLOBAL.CHUNK_SIZE;
		int b_size=CONSTANTS_GLOBAL.BLOCK_SIZE;
		sf::FloatRect player_rect{coords,size};
		int startx=std::floor(coords.x/b_size);
		int starty=std::floor(coords.y/b_size);
		for (int x=startx-10;x<=startx+10;x++){
			for (int y=starty-10;y<=starty+10;y++){
				int cur_chunkx=std::floor(float(x)/c_size);
				int cur_chunky=std::floor(float(y)/c_size);
				int curx_inside=x-cur_chunkx*c_size;
				int cury_inside=y-cur_chunky*c_size;
				if (game_chunks.find({cur_chunkx,cur_chunky})==game_chunks.end()){continue;}
				GAME_CHUNK& cur_chunk=game_chunks[{cur_chunkx,cur_chunky}];
				STATIC_BLOCK& cur_block=cur_chunk.chunk_blocks[curx_inside+cury_inside*c_size];
				if ((cur_block.type==BLOCK_TYPE::WATER && index==0) || (cur_block.type==BLOCK_TYPE::LAVA && index==1)){
					excited_animation=true;
				}
			}
		}
	}


	void PLAYER::VELOCITY_SIDE(INPUT& input,bool flight_mode){
		bool cur_move_left=false;
		bool cur_move_right=false;
		if (index==0){
			cur_move_left=input.player1_left;cur_move_right=input.player1_right;
		} else {
			cur_move_left=input.player2_left;cur_move_right=input.player2_right;
		}
	//moving
		if (flight_mode){
			if (cur_move_left){
				if (velocity.x>-CONSTANTS_GLOBAL.player_max_side_speed_in_cheat_flight){
					velocity.x-=CONSTANTS_GLOBAL.player_acceleration_in_cheat_flight;
				}
			} else if(cur_move_right){
				if (velocity.x<CONSTANTS_GLOBAL.player_max_side_speed_in_cheat_flight){
					velocity.x+=CONSTANTS_GLOBAL.player_acceleration_in_cheat_flight;
				}
			} else {
				velocity.x*=(1-CONSTANTS_GLOBAL.player_speed_loss_in_cheat_flight);
				if (abs(velocity.x)<0.1){velocity.x=0;}
			}
			return;
		}
		if (is_in_water_or_lava){
			if (cur_move_left){
				if (velocity.x>-CONSTANTS_GLOBAL.player_max_side_speed_in_water){
					velocity.x-=CONSTANTS_GLOBAL.player_acceleration_in_water;
				}
			} else if(cur_move_right){
				if (velocity.x<CONSTANTS_GLOBAL.player_max_side_speed_in_water){
					velocity.x+=CONSTANTS_GLOBAL.player_acceleration_in_water;
				}
			} else {
				velocity.x*=(1-CONSTANTS_GLOBAL.player_speed_loss_in_water);
				if (abs(velocity.x)<0.1){velocity.x=0;}
			}
		} else {
				if (cur_move_left){
				if (velocity.x>-CONSTANTS_GLOBAL.player_max_side_speed){
					velocity.x-=CONSTANTS_GLOBAL.player_acceleration;
				}
			} else if(cur_move_right){
				if (velocity.x<CONSTANTS_GLOBAL.player_max_side_speed){
					velocity.x+=CONSTANTS_GLOBAL.player_acceleration;
				}
			} else {
				velocity.x*=(1-CONSTANTS_GLOBAL.player_speed_loss);
				if (abs(velocity.x)<0.1){velocity.x=0;}
			}
		}
		
	}

	void PLAYER::GRAVITY(INPUT& input,bool flight_mode){
		if (flight_mode){
			velocity.y*=0.9;
			if (velocity.y>CONSTANTS_GLOBAL.player_max_vertical_speed_in_cheat_flight){
				velocity.y=CONSTANTS_GLOBAL.player_max_vertical_speed_in_cheat_flight;
			}
			if (velocity.y<-CONSTANTS_GLOBAL.player_max_vertical_speed_in_cheat_flight){
				velocity.y=-CONSTANTS_GLOBAL.player_max_vertical_speed_in_cheat_flight;
			}
			return;
		}

		if (is_in_water_or_lava){
			velocity.y*=0.98;
			if (velocity.y>CONSTANTS_GLOBAL.player_max_vertical_speed_in_water){
				velocity.y=CONSTANTS_GLOBAL.player_max_vertical_speed_in_water;
			}
			if (velocity.y<-CONSTANTS_GLOBAL.player_max_vertical_speed_in_water){
				velocity.y=-CONSTANTS_GLOBAL.player_max_vertical_speed_in_water;
			}
		} else {
			velocity.y+=CONSTANTS_GLOBAL.player_gravity_power;
			if (velocity.y>CONSTANTS_GLOBAL.player_max_vertical_speed){
				velocity.y=CONSTANTS_GLOBAL.player_max_vertical_speed;
			}
		}
	}

	void PLAYER::JUMP(INPUT& input,bool flight_mode){
		bool jump_input=false;
		bool crouch_input=false;
		if (index==0){
			jump_input=input.player1_jump;
			crouch_input=input.player1_down;
		} else {
			jump_input=input.player2_jump;
			crouch_input=input.player2_down;
		}
		if (flight_mode){
			if (jump_input && !crouch_input){
				velocity.y-=CONSTANTS_GLOBAL.player_jump_power_in_cheat_flight;
				if (velocity.y<-CONSTANTS_GLOBAL.player_max_vertical_speed_in_cheat_flight){
					velocity.y=-CONSTANTS_GLOBAL.player_max_vertical_speed_in_cheat_flight;
				}
			}
			if (crouch_input && !jump_input){
				velocity.y+=CONSTANTS_GLOBAL.player_jump_power_in_cheat_flight;
				if (velocity.y>CONSTANTS_GLOBAL.player_max_vertical_speed_in_cheat_flight){
					velocity.y=CONSTANTS_GLOBAL.player_max_vertical_speed_in_cheat_flight;
				}
			}
			return;
		}
		if (is_standing && jump_input){
			velocity.y=-CONSTANTS_GLOBAL.player_jump_power;
			if (velocity.y<-CONSTANTS_GLOBAL.player_max_vertical_speed){
				velocity.y=CONSTANTS_GLOBAL.player_max_vertical_speed;
			}
		}

		if (is_in_water_or_lava){
			if (jump_input && !crouch_input){
				velocity.y-=CONSTANTS_GLOBAL.player_jump_power_in_water;
				if (velocity.y<-CONSTANTS_GLOBAL.player_max_vertical_speed_in_water){
					velocity.y=-CONSTANTS_GLOBAL.player_max_vertical_speed_in_water;
				}
			}
			if (crouch_input && !jump_input){
				velocity.y+=CONSTANTS_GLOBAL.player_jump_power_in_water;
				if (velocity.y>CONSTANTS_GLOBAL.player_max_vertical_speed_in_water){
					velocity.y=CONSTANTS_GLOBAL.player_max_vertical_speed_in_water;
				}
			}
		}
	}