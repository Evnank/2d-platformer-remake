#include "UI_BUTTON.h"


void UI_BUTTON::SETUP(sf::Vector2f setup_position, sf::Vector2f setup_size, BUTTON_TYPE setup_type, std::string setup_string,
	sf::Color setup_start_color, sf::Color setup_end_color, int setup_char_size,bool center_from_start){
		rect=sf::FloatRect(setup_position,setup_size);
		type=setup_type;
		text_string=setup_string;
		start_color=setup_start_color;
		end_color=setup_end_color;
		text_char_size=setup_char_size;

		cur_color=start_color;

		text.setString(text_string);
		text.setPosition(rect.position);
		text.setCharacterSize(text_char_size);
		text.setFillColor(cur_color);
		text.setScale({0.7f,1.f});

		if (center_from_start){
			CENTER();
		}

		rinc=(end_color.r-start_color.r)/100.f;
		ginc=(end_color.g-start_color.g)/100.f;
		binc=(end_color.b-start_color.b)/100.f;
		if (type==BUTTON_TYPE::SETTINGS_EDITOR_TOGGLE || type==BUTTON_TYPE::EDITOR_ENTITY_TOGGLE||
		type==BUTTON_TYPE::EDITOR_SPECIAL_MOVEMENT_ON_BUTTON || type==BUTTON_TYPE::EDITOR_SPECIAL_PAUSE_BUTTON ||
		type==BUTTON_TYPE::EDITOR_IS_LOOPING_TOGGLE || type==BUTTON_TYPE::EDITOR_IMMORTALITY_BUTTON || type==BUTTON_TYPE::EDITOR_FLIGHT_BUTTON){
			is_bool_button=true;
		}

		if (is_bool_button){
			float left=rect.position.x+rect.size.x-40;
			float right=left+100;
			float top=rect.getCenter().y-30;
			float bottom=top+60-line_width;
			distance_total=right-left-2*line_width;
			toggle_rect=sf::FloatRect({left,top},{100,60-line_width});

			rect.size.x+=100;
		}
	}

	void UI_BUTTON::CENTER(){
		text.setOrigin(text.getLocalBounds().position+text.getLocalBounds().size/2.f);
		text.setPosition(rect.position+rect.size/2.f);
	}

	bool UI_BUTTON::IS_PRESSED(INPUT& input,float view_move_y){
		if (rect.contains(input.mouse_window_coords+sf::Vector2f{0.f,view_move_y}) && input.Mouse1){
			input.Mouse1=false;
			return true;
		}
		return false;
	}

	bool UI_BUTTON::IS_RELEASED(INPUT& input,float view_move_y){
		if (rect.contains(input.mouse_window_coords+sf::Vector2f{0.f,view_move_y}) && input.Mouse1_release){
			input.Mouse1_release=false;
			return true;
		}
		return false;
	}

	

	void UI_BUTTON::UPDATE(INPUT& input,std::vector <ENTITY>& entities,EDITOR& editor,SETTINGS& settings, float view_move_y,CAMERA& camera){
		if (rect.contains(input.mouse_window_coords+sf::Vector2f{0.f,view_move_y})){
			conversion_procentile+=CONSTANTS_GLOBAL.UI_BUTTON_COLOR_CHANGE_SPEED;
			if (conversion_procentile>=100){conversion_procentile=100;}
			is_hovering=true;
		} else {
			conversion_procentile-=CONSTANTS_GLOBAL.UI_BUTTON_COLOR_CHANGE_SPEED;
			if (conversion_procentile<=0){conversion_procentile=0;}
			is_hovering=false;
		}
		if (is_toggled){
			current_toggle_procentile+=CONSTANTS_GLOBAL.UI_BUTTON_COLOR_CHANGE_SPEED;
			if (current_toggle_procentile>=100){current_toggle_procentile=100;}
		} else {
			current_toggle_procentile-=CONSTANTS_GLOBAL.UI_BUTTON_COLOR_CHANGE_SPEED;
			if (current_toggle_procentile<=0){current_toggle_procentile=0;}
		}

		switch (type)
				{
				case BUTTON_TYPE::ESCAPE_RESUME:
					if (IS_PRESSED(input,view_move_y)){
						VARIABLES_GLOBAL.game_state=GAME_STATE::PLAYING;
					}		
					break;

				case BUTTON_TYPE::ESCAPE_RESTART:
					if (IS_PRESSED(input,view_move_y)){
						VARIABLES_GLOBAL.game_state=GAME_STATE::PLAYING;
						VARIABLES_GLOBAL.load_level=true;	
					}
					break;

				case BUTTON_TYPE::ESCAPE_SETTINGS:
					if (IS_PRESSED(input,view_move_y)){
						VARIABLES_GLOBAL.game_state=GAME_STATE::SETTINGS;
						VARIABLES_GLOBAL.is_settings_opened_from_menu=false;
					}
					break;

				case BUTTON_TYPE::ESCAPE_MAIN_MENU:
					if (IS_PRESSED(input,view_move_y)){
						VARIABLES_GLOBAL.game_state=GAME_STATE::MAIN_MENU;
						VARIABLES_GLOBAL.request_to_load_level=true;
					}			
					break;



				case BUTTON_TYPE::MAIN_MENU_CONTINUE:
					if (IS_PRESSED(input,view_move_y)){
						VARIABLES_GLOBAL.request_to_continue_from_last_level=true;
					}			
					break;
				case BUTTON_TYPE::MAIN_MENU_SINGLEPLAYER:
					if (IS_PRESSED(input,view_move_y)){
						VARIABLES_GLOBAL.game_state=GAME_STATE::MAIN_MENU;
					}			
					break;
				case BUTTON_TYPE::MAIN_MENU_MULTIPLAYER:
					if (IS_PRESSED(input,view_move_y)){
						VARIABLES_GLOBAL.game_state=GAME_STATE::MAIN_MENU;
					}			
					break;
				case BUTTON_TYPE::MAIN_MENU_SETTINGS:
					if (IS_PRESSED(input,view_move_y)){
						VARIABLES_GLOBAL.game_state=GAME_STATE::SETTINGS;
						VARIABLES_GLOBAL.is_settings_opened_from_menu=true;
					}			
					break;
				case BUTTON_TYPE::MAIN_MENU_QUIT:
					if (IS_PRESSED(input,view_move_y)){
						VARIABLES_GLOBAL.request_to_quit_game=true;
					}			
					break;







				case BUTTON_TYPE::SETTINGS_EDITOR_TOGGLE:
					is_toggled=settings.EDITOR_ON_BUTTON;
					if (IS_PRESSED(input,view_move_y)){
						is_toggled=!is_toggled;	
					}	
					settings.EDITOR_ON_BUTTON=is_toggled;
					editor.editor_special_movement=is_toggled;
					SAVE_SETTINGS(settings);
					break;







				case BUTTON_TYPE::EDITOR_ENTITY_TOGGLE:
					if (IS_PRESSED(input,view_move_y) && editor.editor_vector_of_selected_entity_indexes.size()==0){
						is_toggled=!is_toggled;
					}
					editor.editor_is_entity=is_toggled;
					break;
				case BUTTON_TYPE::EDITOR_IS_LOOPING_TOGGLE:
					if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
						bool& cur_toggle=
						entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]].IS_LOOPING;
						is_toggled=cur_toggle;
						if (IS_PRESSED(input,view_move_y)){
							is_toggled=!is_toggled;
							cur_toggle=is_toggled;
						}
					}
					break;


				case BUTTON_TYPE::EDITOR_BLOCK_SELECT:
					is_toggled=editor.editor_block_selecting;
					if (IS_PRESSED(input,view_move_y)){
						is_toggled=!is_toggled;
					}
					if (is_toggled && input.ESCAPE){
						is_toggled=false;
					}
					editor.editor_block_selecting=is_toggled;
					if (is_toggled){conversion_procentile=100;}
					break;

				case BUTTON_TYPE::EDITOR_BLOCK_WALL:
					if (IS_PRESSED(input,view_move_y)){
						editor.editor_block.type=BLOCK_TYPE::WALL;
						editor.editor_block_selecting=false;
						if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
							auto& cur_block=entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]].block;
							cur_block=STATIC_BLOCK{};
							cur_block.type=editor.editor_block.type;
						}
					}
					break;
				case BUTTON_TYPE::EDITOR_BLOCK_BOOSTER:
					if (IS_PRESSED(input,view_move_y)){
						editor.editor_block.type=BLOCK_TYPE::BOOSTER;
						editor.editor_block_selecting=false;
						if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
							auto& cur_block=entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]].block;
							cur_block=STATIC_BLOCK{};
							cur_block.type=editor.editor_block.type;
						}
					}
					break;
				case BUTTON_TYPE::EDITOR_BLOCK_WATER:
					if (IS_PRESSED(input,view_move_y)){
						editor.editor_block.type=BLOCK_TYPE::WATER;
						editor.editor_block_selecting=false;
						if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
							auto& cur_block=entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]].block;
							cur_block=STATIC_BLOCK{};
							cur_block.type=editor.editor_block.type;
						}
					}
					break;
				case BUTTON_TYPE::EDITOR_BLOCK_LAVA:
					if (IS_PRESSED(input,view_move_y)){
						editor.editor_block.type=BLOCK_TYPE::LAVA;
						editor.editor_block_selecting=false;
						if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
							auto& cur_block=entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]].block;
							cur_block=STATIC_BLOCK{};
							cur_block.type=editor.editor_block.type;
						}
					}
					break;
				case BUTTON_TYPE::EDITOR_BLOCK_LEVER:
					if (IS_PRESSED(input,view_move_y)){
						editor.editor_block.type=BLOCK_TYPE::LEVER;
						editor.editor_block_selecting=false;
						if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
							auto& cur_block=entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]].block;
							cur_block=STATIC_BLOCK{};
							cur_block.type=editor.editor_block.type;
						}
					}
					break;
				case BUTTON_TYPE::EDITOR_BLOCK_BUTTON:
					if (IS_PRESSED(input,view_move_y)){
						editor.editor_block.type=BLOCK_TYPE::BUTTON;
						editor.editor_block_selecting=false;
						if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
							auto& cur_block=entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]].block;
							cur_block=STATIC_BLOCK{};
							cur_block.type=editor.editor_block.type;
						}
					}
					break;


				//index editor
				case BUTTON_TYPE::EDITOR_INDEX_INCREASE:
					if (IS_PRESSED(input,view_move_y)){
						editor.editor_block.index++;
						if (editor.editor_block.index>=100){editor.editor_block.index=100;}
					}
					if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
						auto& cur_entity=entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]];
						cur_entity.block.index=editor.editor_block.index;
					}
					
					break;

				case BUTTON_TYPE::EDITOR_INDEX_DECREASE:
					if (IS_PRESSED(input,view_move_y)){
						editor.editor_block.index--;
						if (editor.editor_block.index<=-1){editor.editor_block.index=-1;}
					}
					if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
						auto& cur_entity=entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]];
						cur_entity.block.index=editor.editor_block.index;
					}
					
					break;
				
				case BUTTON_TYPE::EDITOR_INDEX_SHOW:
					if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
						auto& cur_entity=entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]];
						editor.editor_block.index=cur_entity.block.index;
					}
					text.setString("Index: "+std::to_string(editor.editor_block.index));
					CENTER();
					break;
				

				//lever index editor
				case BUTTON_TYPE::EDITOR_LEVER_INDEX_INCREASE:
					if (IS_PRESSED(input,view_move_y)){
						editor.editor_block.lever_index++;
						if (editor.editor_block.lever_index>=100){editor.editor_block.lever_index=100;}
					}
					if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
						auto& cur_entity=entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]];
						cur_entity.block.lever_index=editor.editor_block.lever_index;
					}
					
					break;

				case BUTTON_TYPE::EDITOR_LEVER_INDEX_DECREASE:
					if (IS_PRESSED(input,view_move_y)){
						editor.editor_block.lever_index--;
						if (editor.editor_block.lever_index<=-1){editor.editor_block.lever_index=-1;}
					}
					if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
						auto& cur_entity=entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]];
						cur_entity.block.lever_index=editor.editor_block.lever_index;
					}
					
					break;
				
				case BUTTON_TYPE::EDITOR_LEVER_INDEX_SHOW:
					if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
						auto& cur_entity=entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]];
						editor.editor_block.lever_index=cur_entity.block.lever_index;
					}
					text.setString("Lever index: "+std::to_string(editor.editor_block.lever_index));
					CENTER();
					break;


				//hor boost editor
				case BUTTON_TYPE::EDITOR_HOR_BOOST_INCREASE:
					if (IS_PRESSED(input,view_move_y)){
						editor.editor_block.hor_boost+=1;
						if (editor.editor_block.index>=100){editor.editor_block.index=100;}
					}
					if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
						auto& cur_entity=entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]];
						cur_entity.block.hor_boost=editor.editor_block.hor_boost;
					}
					
					break;

				case BUTTON_TYPE::EDITOR_HOR_BOOST_DECREASE:
					if (IS_PRESSED(input,view_move_y)){
						editor.editor_block.hor_boost-=1;
						if (editor.editor_block.index<=-1){editor.editor_block.index=-1;}
					}
					if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
						auto& cur_entity=entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]];
						cur_entity.block.hor_boost=editor.editor_block.hor_boost;
					}
					
					break;
				
				case BUTTON_TYPE::EDITOR_HOR_BOOST_SHOW:
					if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
						auto& cur_entity=entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]];
						editor.editor_block.index=cur_entity.block.hor_boost;
					}
					text.setString("Hor_boost: "+std::to_string(int(editor.editor_block.hor_boost)));
					CENTER();
					break;
				//ver boost editor

				case BUTTON_TYPE::EDITOR_VER_BOOST_INCREASE:
					if (IS_PRESSED(input,view_move_y)){
						editor.editor_block.ver_boost+=1;
						if (editor.editor_block.index>=100){editor.editor_block.index=100;}
					}
					if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
						auto& cur_entity=entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]];
						cur_entity.block.ver_boost=editor.editor_block.ver_boost;
					}
					
					break;

				case BUTTON_TYPE::EDITOR_VER_BOOST_DECREASE:
					if (IS_PRESSED(input,view_move_y)){
						editor.editor_block.ver_boost-=1;
						if (editor.editor_block.index<=-1){editor.editor_block.index=-1;}
					}
					if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
						auto& cur_entity=entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]];
						cur_entity.block.ver_boost=editor.editor_block.ver_boost;
					}
					
					break;
				
				case BUTTON_TYPE::EDITOR_VER_BOOST_SHOW:
					if (editor.editor_vector_of_selected_entity_indexes.size()!=0){
						auto& cur_entity=entities[editor.editor_vector_of_selected_entity_indexes[editor.editor_index_in_vector_of_selected_entity_indexes]];
						editor.editor_block.index=cur_entity.block.ver_boost;
					}
					text.setString("VER_boost: "+std::to_string(int(editor.editor_block.ver_boost)));
					CENTER();
					break;




				case BUTTON_TYPE::EDITOR_BLOCK_SHOW:
					text.setString("Block: "+BLOCK_TYPE_TO_STRING(editor.editor_block.type));
					CENTER();
					break;

				case BUTTON_TYPE::EDITOR_INFO:
				{
					std::string string_cords=std::string("\nx: ")+
						std::to_string(int(std::floor(input.mouse_true_coords.x/CONSTANTS_GLOBAL.BLOCK_SIZE)))+
						std::string("; y: ")+
						std::to_string(int(std::floor(input.mouse_true_coords.y/CONSTANTS_GLOBAL.BLOCK_SIZE)));

					text.setString(std::string("EDITOR: ON\nBlock: ")+
						BLOCK_TYPE_TO_STRING(editor.editor_block.type)+
						std::string("\nIndex: ")+
						std::to_string(editor.editor_block.index)+
						std::string("\n")+
						is_entity_on_string(editor.editor_is_entity)+
						std::string("\ncam scale: ")+
						std::format("{:.3f}", camera.scale)+
						string_cords);

					//CENTER();
					break;
				}

				case BUTTON_TYPE::EDITOR_SPECIAL_MOVEMENT_ON_BUTTON:
					is_toggled=editor.editor_special_movement;
					if (IS_PRESSED(input,view_move_y)){
						is_toggled=!is_toggled;
					}
					editor.editor_special_movement=is_toggled;
					if (is_toggled){conversion_procentile=100;}
					break;

				case BUTTON_TYPE::EDITOR_SPECIAL_PAUSE_BUTTON:
					is_toggled=editor.editor_game_pause;
					if (IS_PRESSED(input,view_move_y)){
						is_toggled=!is_toggled;
					}
					editor.editor_game_pause=is_toggled;
					if (is_toggled){conversion_procentile=100;}
					break;

				case BUTTON_TYPE::EDITOR_IMMORTALITY_BUTTON:
					is_toggled=editor.editor_immortaliy;
					if (IS_PRESSED(input,view_move_y)){
						is_toggled=!is_toggled;
					}
					editor.editor_immortaliy=is_toggled;
					if (is_toggled){conversion_procentile=100;}
					break;

				case BUTTON_TYPE::EDITOR_FLIGHT_BUTTON:
					is_toggled=editor.editor_flight;
					if (IS_PRESSED(input,view_move_y)){
						is_toggled=!is_toggled;
					}
					editor.editor_flight=is_toggled;
					if (is_toggled){conversion_procentile=100;}
					break;

				case BUTTON_TYPE::EDITOR_PLAIN_TEXT:
					if (editor.editor_vector_of_selected_entity_indexes.size()==0){
						text.setString("EDITOR");
					} else {
						text.setString("CUSTOMIZE");
					}
					CENTER();
					break;

				case BUTTON_TYPE::EDITOR_SELECTED_ENTITY_NUMBER:
				{
					int size_of_current_vector=editor.editor_vector_of_selected_entity_indexes.size();
					int cur_index_of_vector=editor.editor_index_in_vector_of_selected_entity_indexes;
						text.setString("selected: "+std::to_string(cur_index_of_vector+1)+"/"+std::to_string(size_of_current_vector));
					
					CENTER();
					break;
				}

				case BUTTON_TYPE::EDITOR_SAVE_INDICATOR:
				{
					if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl) && input.S){
						VARIABLES_GLOBAL.save_level=true;
						fade_counter=255;
						point_counter=0;
					}
					fade_counter-=CONSTANTS_GLOBAL.UI_EDITOR_SAVE_INDICATOR_FADE_SPEED;
					if (fade_counter<0){fade_counter=0;}
					cur_color.a=fade_counter;
					if (point_counter<45){
						point_counter++;
					} else {
						point_counter=0;
					}
					std::string cur_new_string="saving";
					for (int i=0;i<point_counter;i+=15){
						cur_new_string+=".";
					}
					text.setString(cur_new_string);
					
					break;
				}

				default:
					break;
				}
		
		cur_color.r=start_color.r+rinc*conversion_procentile;
		cur_color.g=start_color.g+ginc*conversion_procentile;
		cur_color.b=start_color.b+binc*conversion_procentile;
		
	}



	void UI_BUTTON::DRAW(sf::RenderWindow& window){
		//window.setView(CONSTANTS_GLOBAL.default_view);
		sf::VertexArray va(sf::PrimitiveType::Triangles);
		text.setFillColor(cur_color);

		float left=rect.position.x;
		float right=left+rect.size.x;
		float top=rect.position.y;
		float bottom=top+rect.size.y;


		ADD_BOX(va,left,right,top,top-5,background_color);
		if (!is_bool_button){
			
		} else {
			DRAW_TOGGLE_BOX(va);
		}
		

		window.draw(va);
		window.draw(text);
		if (is_hovering){
			text.move({1,1});
			window.draw(text);
			text.move({-2,-2});
			window.draw(text);
			text.move({1,1});
		}
	}

	void UI_BUTTON::DRAW_TOGGLE_BOX(sf::VertexArray& va){
		float left=toggle_rect.position.x;
		float right=left+toggle_rect.size.x;
		float top=toggle_rect.position.y;
		float bottom=top+toggle_rect.size.y;
		float cur_distance=left+line_width+distance_total*current_toggle_procentile/100.f;

		ADD_BOX(va,left,right,top,top+line_width,background_color2);
		ADD_BOX(va,left,left+line_width,top,bottom+line_width,background_color2);
		ADD_BOX(va,left,right+line_width,bottom,bottom+line_width,background_color2);
		ADD_BOX(va,right,right+line_width,top,bottom+line_width,background_color2);

		ADD_BOX(va,left+line_width,cur_distance+line_width,top+line_width,bottom,sf::Color::Green);
		ADD_BOX(va,cur_distance,right,top+line_width,bottom,sf::Color::Red);

		ADD_BOX(va,cur_distance,cur_distance+line_width,top+line_width,bottom,background_color);

	}

	void UI_BUTTON::ADD_BOX(sf::VertexArray& va,float left,float right,float top,float bottom,sf::Color color){
		va.append(sf::Vertex({left,top},color,{0,0}));
		va.append(sf::Vertex({right,top},color,{0,0}));
		va.append(sf::Vertex({left,bottom},color,{0,0}));

		va.append(sf::Vertex({left,bottom},color,{0,0}));
		va.append(sf::Vertex({right,top},color,{0,0}));
		va.append(sf::Vertex({right,bottom},color,{0,0}));
	}