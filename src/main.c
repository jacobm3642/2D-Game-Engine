#include <SDL2/SDL.h>
#include "basic_datatypes.h"
#include "collision.h"
#include "entity_utils.h"
#include "window.h"
#include "rendering.h"
#include "sprites.h"
#include "components.h"
#include "utils.h"
#include "common_entity_signatures.h"
#include "entity_parser.h"
#include <unistd.h>

void load_components()
{
        register_component("Sprite", sizeof(Sprite), sprite_constructor, sprite_deconstructor);
        register_component("Collider", sizeof(Collider), collider_constructor, collider_deconstructor);
}

// should be 640 x 360

int main() 
{
        Window_ctx win_ctx;
        Event_ctx event_ctx = {0};
        init_window_ctx(&win_ctx);
        load_components();  
        
        print_keys("./res/toml/test.toml");

        unsigned long long sig = PSC_entity;
        Entity *e = init_entity_internal(sig);
        read_tga("./res/sprites/test_cross.tga", (Sprite *)get_component_by_name("Sprite", *e));
        set_2d_pos(*e, 40, 10);

        Entity *e2 = init_entity_internal(sig);
        read_tga("./res/sprites/test_cross.tga", (Sprite *)get_component_by_name("Sprite", *e2));
        set_2d_pos(*e2, 10, 10);
        
        Entity *e3 = init_entity_internal(sig);
        read_tga("./res/sprites/pink_shade.tga", (Sprite *)get_component_by_name("Sprite", *e3));
        set_2d_pos(*e3, 10, 10);

        Sprite *s = get_component_by_name("Sprite", *e3);
        s->layer = 1;

        fit_collider_to_square_sprite(e);
        fit_collider_to_square_sprite(e2);

        vec2 *pos = get_pos_vec2_from_entity(*e);

        event_ctx.running = 1;
        
        float speed = 0.1;

        while (event_ctx.running) {
                

                handle_events(&event_ctx);
       
                pos->x -= speed;

                clear_world_space();
                
                if (entity_collision(*e, *e2)) {
                        speed *= -1;
                        if (speed > 0) {
                                set_2d_pos(*e2, 10, 10);
                        } else {
                                set_2d_pos(*e2, 100, 10);
                        }
                }

                draw_all_entitys();

                draw_collider(get_component_by_name("Collider", *e));
                draw_collider(get_component_by_name("Collider", *e2));

                write_world_space_to_pixel_space();
                SDL_UpdateWindowSurface(win_ctx.window);
        }

        SDL_DestroyWindow(win_ctx.window);
        return 0;
}
