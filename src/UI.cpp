#include "UI.h"

void USER_INTERFACE::SETUP(){
	//escape menu
		CREATE_BUTTON({1000,280},{0,100},BUTTON_TYPE::ESCAPE_PAUSED,"PAUSED",sf::Color(255,255,255),sf::Color(255,255,255),110,true);
		CREATE_BUTTON({850,400},{300,100},BUTTON_TYPE::ESCAPE_RESUME,"Resume",sf::Color(253,132,0),sf::Color(0,253,0),60,true);
		CREATE_BUTTON({850,500},{300,100},BUTTON_TYPE::ESCAPE_RESTART,"Restart",sf::Color(253,132,0),sf::Color(0,253,0),60,true);
		CREATE_BUTTON({850,600},{300,100},BUTTON_TYPE::ESCAPE_SETTINGS,"Settings",sf::Color(253,132,0),sf::Color(0,253,0),60,true);
		CREATE_BUTTON({850,700},{300,100},BUTTON_TYPE::ESCAPE_MAIN_MENU,"Main Menu",sf::Color(253,132,0),sf::Color(0,253,0),50,true);
		CREATE_BUTTON({550,200},{400,100},BUTTON_TYPE::SETTINGS_EDITOR_TOGGLE,"Editor mode",sf::Color(253,132,0),sf::Color(0,253,0),50,true);

	//main menu
	//CREATE_BUTTON({1000,280},{0,100},BUTTON_TYPE::MAIN_MENU_SPARE_TEXT,"Main Menu",sf::Color(255,255,255),sf::Color(255,255,255),80,true);
	CREATE_BUTTON({800,300},{400,100},BUTTON_TYPE::MAIN_MENU_CONTINUE,"Continue",sf::Color(253,132,0),sf::Color(0,253,0),60,true);
	CREATE_BUTTON({800,400},{400,100},BUTTON_TYPE::MAIN_MENU_SINGLEPLAYER,"Singleplayer",sf::Color(253,132,0),sf::Color(0,253,0),60,true);
	CREATE_BUTTON({800,500},{400,100},BUTTON_TYPE::MAIN_MENU_MULTIPLAYER,"Multiplayer",sf::Color(253,132,0),sf::Color(0,253,0),60,true);
	CREATE_BUTTON({800,600},{400,100},BUTTON_TYPE::MAIN_MENU_SETTINGS,"Settings",sf::Color(253,132,0),sf::Color(0,253,0),60,true);
	CREATE_BUTTON({800,700},{400,100},BUTTON_TYPE::MAIN_MENU_QUIT,"Quit Game",sf::Color(253,132,0),sf::Color(0,253,0),60,true);
	//editor menu
		CREATE_BUTTON({200,10},{0,100},BUTTON_TYPE::EDITOR_PLAIN_TEXT,"EDITOR",sf::Color(255,255,255),sf::Color(255,255,255),70,true);

		CREATE_BUTTON({20,120},{250,100},BUTTON_TYPE::EDITOR_ENTITY_TOGGLE,"Is entity",sf::Color(253,132,0),sf::Color(0,253,0),30,true);
		CREATE_BUTTON({20,120},{250,100},BUTTON_TYPE::EDITOR_IS_LOOPING_TOGGLE,"IS LOOPING",sf::Color(253,132,0),sf::Color(0,253,0),35,true);

		CREATE_BUTTON({20,220},{350,100},BUTTON_TYPE::EDITOR_BLOCK_SELECT,"Select block",sf::Color(253,132,0),sf::Color(0,253,0),50,true);

		CREATE_BUTTON({20,320},{350,100},BUTTON_TYPE::EDITOR_INDEX_SHOW,"",sf::Color(255,255,255),sf::Color(255,255,255),70,true);
		CREATE_BUTTON({20,420},{175,100},BUTTON_TYPE::EDITOR_INDEX_INCREASE,"+",sf::Color(253,132,0),sf::Color(0,253,0),70,true);
		CREATE_BUTTON({195,420},{175,100},BUTTON_TYPE::EDITOR_INDEX_DECREASE,"-",sf::Color(253,132,0),sf::Color(0,253,0),70,true);

		CREATE_BUTTON({20,920},{350,100},BUTTON_TYPE::EDITOR_LEVER_INDEX_SHOW,"",sf::Color(255,255,255),sf::Color(255,255,255),50,true);
		CREATE_BUTTON({20,1020},{175,100},BUTTON_TYPE::EDITOR_LEVER_INDEX_INCREASE,"+",sf::Color(253,132,0),sf::Color(0,253,0),70,true);
		CREATE_BUTTON({195,1020},{175,100},BUTTON_TYPE::EDITOR_LEVER_INDEX_DECREASE,"-",sf::Color(253,132,0),sf::Color(0,253,0),70,true);

		CREATE_BUTTON({20,920},{350,100},BUTTON_TYPE::EDITOR_HOR_BOOST_SHOW,"",sf::Color(255,255,255),sf::Color(255,255,255),50,true);
		CREATE_BUTTON({20,1020},{175,100},BUTTON_TYPE::EDITOR_HOR_BOOST_INCREASE,"+",sf::Color(253,132,0),sf::Color(0,253,0),50,true);
		CREATE_BUTTON({195,1020},{175,100},BUTTON_TYPE::EDITOR_HOR_BOOST_DECREASE,"-",sf::Color(253,132,0),sf::Color(0,253,0),50,true);

		CREATE_BUTTON({20,1120},{350,100},BUTTON_TYPE::EDITOR_VER_BOOST_SHOW,"",sf::Color(255,255,255),sf::Color(255,255,255),50,true);
		CREATE_BUTTON({20,1220},{175,100},BUTTON_TYPE::EDITOR_VER_BOOST_INCREASE,"+",sf::Color(253,132,0),sf::Color(0,253,0),50,true);
		CREATE_BUTTON({195,1220},{175,100},BUTTON_TYPE::EDITOR_VER_BOOST_DECREASE,"-",sf::Color(253,132,0),sf::Color(0,253,0),50,true);

		CREATE_BUTTON({20,520},{350,100},BUTTON_TYPE::EDITOR_BLOCK_SHOW,"",sf::Color(255,255,255),sf::Color(255,255,255),50,true);

		CREATE_BUTTON({20,6020},{350,100},BUTTON_TYPE::EDITOR_SELECTED_ENTITY_NUMBER,"",sf::Color(255,255,255),sf::Color(255,255,255),50,true);

		CREATE_BUTTON({20,720},{250,100},BUTTON_TYPE::EDITOR_SPECIAL_MOVEMENT_ON_BUTTON,"free move ",sf::Color(253,132,0),sf::Color(0,253,0),30,true);

		CREATE_BUTTON({20,820},{250,100},BUTTON_TYPE::EDITOR_SPECIAL_PAUSE_BUTTON,"paused ",sf::Color(253,132,0),sf::Color(0,253,0),30,true);

		CREATE_BUTTON({20,920},{250,100},BUTTON_TYPE::EDITOR_IMMORTALITY_BUTTON,"immortality ",sf::Color(253,132,0),sf::Color(0,253,0),30,true);

		CREATE_BUTTON({20,1020},{250,100},BUTTON_TYPE::EDITOR_FLIGHT_BUTTON,"flight ",sf::Color(253,132,0),sf::Color(0,253,0),30,true);


		CREATE_BUTTON({1700,920},{0,100},BUTTON_TYPE::EDITOR_SAVE_INDICATOR,"",sf::Color(255,255,255),sf::Color(255,255,255),50,true);

		
	//editor menu block selecting
		CREATE_BUTTON({20,320},{350,100},BUTTON_TYPE::EDITOR_BLOCK_WALL,"WALL",sf::Color(253,132,0),sf::Color(0,253,0),50,true);
		CREATE_BUTTON({20,420},{350,100},BUTTON_TYPE::EDITOR_BLOCK_BOOSTER,"BOOSTER",sf::Color(253,132,0),sf::Color(0,253,0),50,true);
		CREATE_BUTTON({20,520},{350,100},BUTTON_TYPE::EDITOR_BLOCK_WATER,"WATER",sf::Color(253,132,0),sf::Color(0,253,0),50,true);
		CREATE_BUTTON({20,620},{350,100},BUTTON_TYPE::EDITOR_BLOCK_LAVA,"LAVA",sf::Color(253,132,0),sf::Color(0,253,0),50,true);
		CREATE_BUTTON({20,720},{350,100},BUTTON_TYPE::EDITOR_BLOCK_LEVER,"LEVER",sf::Color(253,132,0),sf::Color(0,253,0),50,true);
		CREATE_BUTTON({20,820},{350,100},BUTTON_TYPE::EDITOR_BLOCK_BUTTON,"BUTTON",sf::Color(253,132,0),sf::Color(0,253,0),50,true);


	//editor on screen info
		CREATE_BUTTON({0,0},{0,100},BUTTON_TYPE::EDITOR_INFO,"",sf::Color(253,132,0),sf::Color(0,253,0),50,false);
			
	}
	void USER_INTERFACE::UPDATE(INPUT& input,std::vector <ENTITY>& entities,EDITOR& editor,SETTINGS& settings,CAMERA& camera){
		if (editor.editor_open){
			if (!editor.MOUSE_NOT_ON_EDITOR(input)){
				int m_wheel=input.mouse_wheel_movement;
				cur_scroll-=m_wheel*50;
				if (cur_scroll>1000){cur_scroll=1000;}
				if (cur_scroll<0){cur_scroll=0;}
			}
		} else {
			cur_scroll=0;
		}
		
		if (input.ESCAPE){
			switch (VARIABLES_GLOBAL.game_state)
			{
			case GAME_STATE::PLAYING:

				if (editor.editor_block_selecting){
					editor.editor_block_selecting=false;
				} else if(editor.editor_open){
					editor.editor_open=false;
				} else {
					VARIABLES_GLOBAL.game_state=GAME_STATE::ESCAPE;
				}

				break;
			case GAME_STATE::ESCAPE:
				VARIABLES_GLOBAL.game_state=GAME_STATE::PLAYING;
				break;
			case GAME_STATE::SETTINGS:
				if (VARIABLES_GLOBAL.is_settings_opened_from_menu){
					VARIABLES_GLOBAL.game_state=GAME_STATE::MAIN_MENU;
				} else{
					VARIABLES_GLOBAL.game_state=GAME_STATE::ESCAPE;
				}
				break;
			
			
			default:
				break;
			}
		}
		if (input.TAB && settings.EDITOR_ON_BUTTON){
			editor.editor_open=!editor.editor_open;
		}


		if (VARIABLES_GLOBAL.game_state==GAME_STATE::ESCAPE || VARIABLES_GLOBAL.game_state==GAME_STATE::SETTINGS){
			background_darkening+=CONSTANTS_GLOBAL.background_darkening_speed;
			if (background_darkening>CONSTANTS_GLOBAL.background_darkening_limit){background_darkening=CONSTANTS_GLOBAL.background_darkening_limit;}
		} else {
			background_darkening-=CONSTANTS_GLOBAL.background_darkening_speed;
			if (background_darkening<=0){background_darkening=0;}
		}
		for (auto& cur_button:buttons){
			if (CHECK_IF_UPDATE_BUTTON(cur_button,editor,settings,entities)){
				cur_button.UPDATE(input,entities,editor,settings,cur_scroll,camera);
			}
		}
	}

	void USER_INTERFACE::DRAW_BACKGROUND_BLUR(sf::RenderWindow& window){
		sf::Vector2f size=window.getView().getSize();
		sf::Vector2f pos=window.getView().getCenter()-size/2.f;
		float left=pos.x;
		float right=left+size.x;
		float top=pos.y;
		float bottom=top+size.y;
		sf::Color color(0,0,0,background_darkening);
		sf::VertexArray va(sf::PrimitiveType::Triangles);

		va.append(sf::Vertex({left,top},color,{0,0}));
		va.append(sf::Vertex({right,top},color,{0,0}));
		va.append(sf::Vertex({left,bottom},color,{0,0}));

		va.append(sf::Vertex({left,bottom},color,{0,0}));
		va.append(sf::Vertex({right,top},color,{0,0}));
		va.append(sf::Vertex({right,bottom},color,{0,0}));

		window.draw(va);
	}

	void USER_INTERFACE::DRAW_BACKGROUND(sf::RenderWindow& window,EDITOR& editor){
		float left=0;
		float right=0;
		float top=0;
		float bottom=0;
		float t_x_size=GLOBAL_ASSETS.ESCAPE_TEXTURE.getSize().x;
		float t_y_size=GLOBAL_ASSETS.ESCAPE_TEXTURE.getSize().y;
		sf::Color color=sf::Color::White;
		sf::VertexArray va(sf::PrimitiveType::Triangles);

		switch (VARIABLES_GLOBAL.game_state)
		{
		case GAME_STATE::ESCAPE:
				left=750;
				top=250;
				right=left+500;
				bottom=top+600;
				va.append(sf::Vertex({left,top},color,{0,0}));
				va.append(sf::Vertex({right,top},color,{t_x_size,0}));
				va.append(sf::Vertex({left,bottom},color,{0,t_y_size}));

				va.append(sf::Vertex({left,bottom},color,{0,t_y_size}));
				va.append(sf::Vertex({right,top},color,{t_x_size,0}));
				va.append(sf::Vertex({right,bottom},color,{t_x_size,t_y_size}));


				window.draw(va,&GLOBAL_ASSETS.ESCAPE_TEXTURE);
			break;
		case GAME_STATE::MAIN_MENU:
				left=750;
				top=250;
				right=left+500;
				bottom=top+600;
				va.append(sf::Vertex({left,top},color,{0,0}));
				va.append(sf::Vertex({right,top},color,{t_x_size,0}));
				va.append(sf::Vertex({left,bottom},color,{0,t_y_size}));

				va.append(sf::Vertex({left,bottom},color,{0,t_y_size}));
				va.append(sf::Vertex({right,top},color,{t_x_size,0}));
				va.append(sf::Vertex({right,bottom},color,{t_x_size,t_y_size}));


				window.draw(va,&GLOBAL_ASSETS.ESCAPE_TEXTURE);
			break;

		case GAME_STATE::PLAYING:
			if (editor.editor_open){
				color=sf::Color(100,100,100,100);
				left=0;
				top=0;
				right=left+400;
				bottom=top+2000;
				va.append(sf::Vertex({left,top},color,{0,0}));
				va.append(sf::Vertex({right,top},color,{0,0}));
				va.append(sf::Vertex({left,bottom},color,{0,0}));

				va.append(sf::Vertex({left,bottom},color,{0,0}));
				va.append(sf::Vertex({right,top},color,{0,0}));
				va.append(sf::Vertex({right,bottom},color,{0,0}));

			}
			window.draw(va);
			break;

		default:
			break;
		}
	
		
	

		
	}

	void USER_INTERFACE::DRAW(sf::RenderWindow& window,EDITOR& editor,SETTINGS& settings,std::vector<ENTITY>& entities){
		sf::View ui_view=CONSTANTS_GLOBAL.default_view;
		ui_view.move({0.f,cur_scroll});
		window.setView(ui_view);
		DRAW_BACKGROUND_BLUR(window);
		DRAW_BACKGROUND(window,editor);
		for (auto& cur_button:buttons){
			if (CHECK_IF_UPDATE_BUTTON(cur_button,editor,settings,entities)){
				cur_button.DRAW(window);
			}
		}
	}

	void USER_INTERFACE::CREATE_BUTTON(sf::Vector2f setup_position, sf::Vector2f setup_size, BUTTON_TYPE setup_type, std::string setup_string,
	sf::Color setup_start_color, sf::Color setup_end_color, int setup_char_size,bool center_from_start){
		UI_BUTTON cur_button;
		cur_button.SETUP(setup_position, setup_size, setup_type, setup_string, setup_start_color, setup_end_color, setup_char_size,center_from_start);
		buttons.push_back(cur_button);
	}

	bool USER_INTERFACE::CHECK_IF_UPDATE_BUTTON(UI_BUTTON& cur_button,EDITOR& editor,SETTINGS& settings,std::vector<ENTITY>& entities){
		BUTTON_TYPE type=cur_button.type;
		GAME_STATE state=VARIABLES_GLOBAL.game_state;
			switch (type)
			{
			case BUTTON_TYPE::ESCAPE_RESUME:
				if (state==GAME_STATE::ESCAPE){return true;}
				break;

			case BUTTON_TYPE::ESCAPE_RESTART:
				if (state==GAME_STATE::ESCAPE){return true;}
				break;

			case BUTTON_TYPE::ESCAPE_SETTINGS:
				if (state==GAME_STATE::ESCAPE){return true;}
				break;

			case BUTTON_TYPE::ESCAPE_MAIN_MENU:
				if (state==GAME_STATE::ESCAPE){return true;}
				break;
			case BUTTON_TYPE::ESCAPE_PAUSED:
				if (state==GAME_STATE::ESCAPE){return true;}
				break;
			case BUTTON_TYPE::SETTINGS_EDITOR_TOGGLE:
				if (state==GAME_STATE::SETTINGS){return true;}
				break;

			case BUTTON_TYPE::MAIN_MENU_SINGLEPLAYER:
				if (state==GAME_STATE::MAIN_MENU){return true;}
				break;
			case BUTTON_TYPE::MAIN_MENU_MULTIPLAYER:
				if (state==GAME_STATE::MAIN_MENU){return true;}
				break;
			case BUTTON_TYPE::MAIN_MENU_SETTINGS:
				if (state==GAME_STATE::MAIN_MENU){return true;}
				break;
			case BUTTON_TYPE::MAIN_MENU_QUIT:
				if (state==GAME_STATE::MAIN_MENU){return true;}
				break;
			case BUTTON_TYPE::MAIN_MENU_CONTINUE:
				if (state==GAME_STATE::MAIN_MENU){return true;}
				break;
			case BUTTON_TYPE::MAIN_MENU_SPARE_TEXT:
				if (state==GAME_STATE::MAIN_MENU){return true;}
				break;


			case BUTTON_TYPE::EDITOR_BLOCK_SELECT:
				if (state==GAME_STATE::PLAYING && editor.editor_open){return true;}
				break;
			case BUTTON_TYPE::EDITOR_ENTITY_TOGGLE:
				if (state==GAME_STATE::PLAYING && editor.editor_open && editor.editor_vector_of_selected_entity_indexes.size()==0){return true;}
				break;
			case BUTTON_TYPE::EDITOR_IS_LOOPING_TOGGLE:
				if (state==GAME_STATE::PLAYING && editor.editor_open && editor.editor_vector_of_selected_entity_indexes.size()!=0){return true;}
				break;

			case BUTTON_TYPE::EDITOR_BLOCK_WALL:
				if (state==GAME_STATE::PLAYING && editor.editor_open && editor.editor_block_selecting){return true;}
				break;
			case BUTTON_TYPE::EDITOR_BLOCK_BOOSTER:
				if (state==GAME_STATE::PLAYING && editor.editor_open && editor.editor_block_selecting){return true;}
				break;
			case BUTTON_TYPE::EDITOR_BLOCK_WATER:
				if (state==GAME_STATE::PLAYING && editor.editor_open && editor.editor_block_selecting){return true;}
				break;
			case BUTTON_TYPE::EDITOR_BLOCK_LAVA:
				if (state==GAME_STATE::PLAYING && editor.editor_open && editor.editor_block_selecting){return true;}
				break;
			case BUTTON_TYPE::EDITOR_BLOCK_LEVER:
				if (state==GAME_STATE::PLAYING && editor.editor_open && editor.editor_block_selecting){return true;}
				break;
			case BUTTON_TYPE::EDITOR_BLOCK_BUTTON:
				if (state==GAME_STATE::PLAYING && editor.editor_open && editor.editor_block_selecting){return true;}
				break;
			

			case BUTTON_TYPE::EDITOR_INDEX_SHOW:
				if (state==GAME_STATE::PLAYING && editor.editor_open && !editor.editor_block_selecting){return true;}
				break;
			case BUTTON_TYPE::EDITOR_INDEX_INCREASE:
				if (state==GAME_STATE::PLAYING && editor.editor_open && !editor.editor_block_selecting){return true;}
				break;
			case BUTTON_TYPE::EDITOR_INDEX_DECREASE:
				if (state==GAME_STATE::PLAYING && editor.editor_open && !editor.editor_block_selecting){return true;}
				break;

			case BUTTON_TYPE::EDITOR_LEVER_INDEX_SHOW:
				if (state==GAME_STATE::PLAYING && editor.editor_open && !editor.editor_block_selecting &&
				editor.editor_block.type==BLOCK_TYPE::LEVER){return true;}
				break;
			case BUTTON_TYPE::EDITOR_LEVER_INDEX_INCREASE:
				if (state==GAME_STATE::PLAYING && editor.editor_open && !editor.editor_block_selecting &&
				editor.editor_block.type==BLOCK_TYPE::LEVER){return true;}
				break;
			case BUTTON_TYPE::EDITOR_LEVER_INDEX_DECREASE:
				if (state==GAME_STATE::PLAYING && editor.editor_open && !editor.editor_block_selecting &&
				editor.editor_block.type==BLOCK_TYPE::LEVER){return true;}
				break;

			case BUTTON_TYPE::EDITOR_HOR_BOOST_SHOW:
				if (state==GAME_STATE::PLAYING && editor.editor_open && !editor.editor_block_selecting){
					if (editor.editor_block.type==BLOCK_TYPE::BOOSTER){return true;} else {editor.editor_block.hor_boost=0;}
				}
			case BUTTON_TYPE::EDITOR_HOR_BOOST_INCREASE:
				if (state==GAME_STATE::PLAYING && editor.editor_open && !editor.editor_block_selecting && 
					editor.editor_block.type==BLOCK_TYPE::BOOSTER){return true;}
				break;
			case BUTTON_TYPE::EDITOR_HOR_BOOST_DECREASE:
				if (state==GAME_STATE::PLAYING && editor.editor_open && !editor.editor_block_selecting && 
					editor.editor_block.type==BLOCK_TYPE::BOOSTER){return true;}
				break;


			case BUTTON_TYPE::EDITOR_VER_BOOST_SHOW:
				if (state==GAME_STATE::PLAYING && editor.editor_open && !editor.editor_block_selecting){
					if (editor.editor_block.type==BLOCK_TYPE::BOOSTER){return true;} else {editor.editor_block.ver_boost=0;}
				}	
				break;
			case BUTTON_TYPE::EDITOR_VER_BOOST_INCREASE:
				if (state==GAME_STATE::PLAYING && editor.editor_open && !editor.editor_block_selecting && 
					editor.editor_block.type==BLOCK_TYPE::BOOSTER){return true;}
				break;
			case BUTTON_TYPE::EDITOR_VER_BOOST_DECREASE:
				if (state==GAME_STATE::PLAYING && editor.editor_open && !editor.editor_block_selecting && 
					editor.editor_block.type==BLOCK_TYPE::BOOSTER){return true;}
				break;

			case BUTTON_TYPE::EDITOR_BLOCK_SHOW:
				if (state==GAME_STATE::PLAYING && editor.editor_open && !editor.editor_block_selecting){return true;}
				break;
			case BUTTON_TYPE::EDITOR_INFO:
				if (state==GAME_STATE::PLAYING && !editor.editor_open && settings.EDITOR_ON_BUTTON){return true;}
				break;
			case BUTTON_TYPE::EDITOR_SPECIAL_MOVEMENT_ON_BUTTON:
				if (state==GAME_STATE::PLAYING && editor.editor_open && settings.EDITOR_ON_BUTTON && 
					!editor.editor_block_selecting){return true;}
				break;
			case BUTTON_TYPE::EDITOR_SPECIAL_PAUSE_BUTTON:
				if (state==GAME_STATE::PLAYING && editor.editor_open && settings.EDITOR_ON_BUTTON && 
					!editor.editor_block_selecting){return true;}
				break;
			case BUTTON_TYPE::EDITOR_IMMORTALITY_BUTTON:
				if (state==GAME_STATE::PLAYING && editor.editor_open && settings.EDITOR_ON_BUTTON && 
					!editor.editor_block_selecting){return true;}
				break;
			case BUTTON_TYPE::EDITOR_FLIGHT_BUTTON:
				if (state==GAME_STATE::PLAYING && editor.editor_open && settings.EDITOR_ON_BUTTON && 
					!editor.editor_block_selecting){return true;}
				break;
			case BUTTON_TYPE::EDITOR_PLAIN_TEXT:
				if (state==GAME_STATE::PLAYING && editor.editor_open && settings.EDITOR_ON_BUTTON){return true;}
				break;
			case BUTTON_TYPE::EDITOR_SELECTED_ENTITY_NUMBER:
				if (state==GAME_STATE::PLAYING && editor.editor_open && settings.EDITOR_ON_BUTTON &&
				editor.editor_vector_of_selected_entity_indexes.size()!=0){return true;}
				break;
			case BUTTON_TYPE::EDITOR_SAVE_INDICATOR:
				if (state==GAME_STATE::PLAYING && settings.EDITOR_ON_BUTTON){return true;}
				break;
			
			
			default:
				break;
			}

		return false;
	}