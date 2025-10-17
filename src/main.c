#include "basic_datatypes.h"
#include "collision.h"
#include "common_entity_signatures.h"
#include "components.h"
#include "entity_parser.h"
#include "entity_utils.h"
#include "hash_table.h"
#include "rendering.h"
#include "sprites.h"
#include "update.h"
#include "utils.h"
#include "window.h"
#include <SDL2/SDL.h>
#include <stdio.h>
#include <unistd.h>

void load_components() {
        register_component("Sprite", sizeof(Sprite), sprite_constructor,
                           sprite_deconstructor);
        register_component("Collider", sizeof(Collider), collider_constructor,
                           collider_deconstructor);
        register_component("Update", sizeof(Update), NULL, NULL);
}

void move(Entity *e) {
        float speed = *(float *)get_knowladge(e, "speed");
        vec2 *pos = get_pos_vec2_from_entity(*e);
        pos->x -= speed * *(double *)get_knowladge(e, "deltatime");
}

// should be 640 x 360

int main() {
        // init the env
        Window_ctx win_ctx;
        Event_ctx event_ctx = {0};
        init_window_ctx(&win_ctx);
        load_components();
        
        // load some entitys
        Entity *e = genrate_entity_from_path("./res/toml/test.toml", "entity/player");

        Entity *e2 = genrate_entity_from_path("./res/toml/test.toml", "entity/player");
        set_2d_pos(*e2, 10, 10);

        genrate_entity_from_path("./res/toml/test.toml", "entity/shade");

        // set up deltatime

        Uint64 NOW = SDL_GetPerformanceCounter();
        Uint64 LAST = 0;
        double deltaTime = 0;
        
        // config an entity

        float speed = 100;

        add_knowladge(e, "speed", &speed);
        add_knowladge(e, "deltatime", &deltaTime);
        set_update_ptr(e, move);

        event_ctx.running = 1;

        while (event_ctx.running) {

                LAST = NOW;
                NOW = SDL_GetPerformanceCounter();

                deltaTime = (double)(((NOW - LAST)*1000 / (double)SDL_GetPerformanceFrequency()) * 0.001);

                handle_events(&event_ctx);

                clear_world_space();

                if (entity_collision(*e, *e2)) {
                        speed *= -1;
                        if (speed > 0) {
                                set_2d_pos(*e2, 10, 10);
                        } else {
                                set_2d_pos(*e2, 100, 10);
                        }
                }

                update_all_entitys(); 

                draw_all_entitys();

                draw_collider(e);
                draw_collider(e2);

                write_world_space_to_pixel_space();
                SDL_UpdateWindowSurface(win_ctx.window);
        }

        SDL_DestroyWindow(win_ctx.window);
        return 0;
}
