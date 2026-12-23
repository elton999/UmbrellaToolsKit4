#define UMBRELLA_PROJECT_PATH PROJECT_PATH
#define UMBRELLA_RESOURCE_PATH UMBRELLA_PROJECT_PATH "src/project/content/"

#ifdef PLATAFORM_OS_WIN

#ifdef DEBUG_BUILD
#define UMBRELLA_RESOURCE_BUILD_PATH UMBRELLA_PROJECT_PATH "out/build/x64-Debug/content/"
#else
#define UMBRELLA_RESOURCE_BUILD_PATH UMBRELLA_PROJECT_PATH "out/build/x64-Release/content/"
#endif

#else // linux plataform as a default os
#define UMBRELLA_RESOURCE_BUILD_PATH UMBRELLA_PROJECT_PATH "out/build/linux-debug/content/"
#endif

#define UMBRELLA_RESOURCE_LIST_BUILD_PATH UMBRELLA_RESOURCE_BUILD_PATH "resource_list.rl"
#define UMBRELLA_RESOURCE_LIST_PATH UMBRELLA_RESOURCE_PATH "resource_list.rl"
