#ifndef COMPONENTS_H
#define COMPONENTS_H

#include <stddef.h>

#define MAX_COMPONENTS 64

// Forward declarations
typedef struct ComponentRegistry ComponentRegistry;
typedef struct Entity Entity;

// Component type definition
typedef struct ComponentType {
    size_t size;
    const char* name;
    void (*constructor)(void* component);
    void (*destructor)(void* component);
} ComponentType;

// Entity structure
typedef struct Entity {
    unsigned long long component_signature;
    void *component_object;
    unsigned int entity_id;
} Entity;

// Global component registry
extern ComponentRegistry* g_component_registry;

// Core system functions
void init_component_system(void);
void cleanup_component_system(void);

// Component registration
int register_component(const char* name, size_t size, 
                      void (*constructor)(void*), 
                      void (*destructor)(void*));

// Component management
int get_component_id(const char* name);
size_t get_component_size(int component_id);
const char* get_component_name(int component_id);

// Entity functions
void enable_component_by_id(int component_id, unsigned long long *signature);
void enable_component_by_name(const char* name, unsigned long long *signature);
Entity init_entity(unsigned long long signature);
void destroy_entity(Entity* entity);
void* get_component(int component_id, Entity entity);
void* get_component_by_name(const char* name, Entity entity);

// Utility functions
void print_binary(unsigned long long value);
void print_entity_components(Entity entity);

// Built-in component types (for backward compatibility)
typedef struct Jumptable {
    void *comptr[64];        
} Jumptable;

typedef enum Position_Type {
    P2D, P3D, P4D, PQuaternion
} Position_Type;

struct vec2c {
    float x;
    float y;
};

struct vec3 {
    float x;
    float y;
    float z;
};

struct vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct Quaternion {
    float r;
    float i;
    float j;
    float k;
};

typedef struct Position {
    Position_Type pos_t;
    union Position_Data {
        struct vec2c pos2;
        struct vec3 pos3;
        struct vec4 pos4;
        struct Quaternion quaternion;
    } position_Data;
} Position;

// Component constructors for built-in types
void jumptable_constructor(void* component);
void position_constructor(void* component);

#endif
