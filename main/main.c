#include <stdio.h>
#include <string.h>
#include <lua.h>
#include <lualib.h>
#include <lauxlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_heap_caps.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "nvs_flash.h"
#include "esp_log.h"
#include "esp_vfs.h"
#include "esp_littlefs.h"
#include <dirent.h>

#define LUA_FILE_PATH "/assets"
#define WIFI_SCAN_LIST_SIZE 10

static const char *TAG = "haystat2";

void init_filesystem() {
  ESP_LOGI(TAG, "Initializing File System");

  esp_vfs_littlefs_conf_t conf = {
    .base_path = LUA_FILE_PATH,
    .dont_mount = false,
    .format_if_mount_failed = false,
    .partition_label = "assets"
  };

  esp_err_t err = esp_vfs_littlefs_register(&conf);

  if (err != ESP_OK) {
    ESP_LOGE(TAG, "Failed to mount or format filesystem");
  } else {
    ESP_LOGI(TAG, "Filesystem mounted at %s", LUA_FILE_PATH);
  }
}

void log_memory_usage(const char *message) {
  ESP_LOGI(
    TAG,
    "Free heap: %d, Min free heap: %d, Largest free block: %d, %s",
    heap_caps_get_free_size(MALLOC_CAP_DEFAULT),
    heap_caps_get_minimum_free_size(MALLOC_CAP_DEFAULT),
    heap_caps_get_largest_free_block(MALLOC_CAP_DEFAULT),
    message
  );
}

void run_lua_file(const char *filename, const char *name) {
  ESP_LOGI(TAG, "Starting Lua from file: %s", name);

  log_memory_usage("Starting Haystat 2");

  lua_State *L = luaL_newstate();

  if (L == NULL) {
    ESP_LOGE(TAG, "Failed to create new Lua state");

    return;
  }

  log_memory_usage("After luaL_newstate");

  luaL_openlibs(L);

  // Set the Lua module search path to include the assets directory
  if (luaL_dostring(L, "package.path = package.path .. ';./?.lua;/assets/?.lua'")) {
    ESP_LOGE(TAG, "Failed to set package.path: %s", lua_tostring(L, -1));

    // Remove error message from the stack
    lua_pop(L, 1);
  }

  log_memory_usage("After luaL_openlibs");

  // Construct the full file path
  char full_path[128];

  snprintf(full_path, sizeof(full_path), LUA_FILE_PATH "/%s", filename);

  if (luaL_dofile(L, full_path) == LUA_OK) {
    lua_pop(L, lua_gettop(L));
  } else {
    ESP_LOGE(
      TAG,
      "Error running Lua script from file '%s': %s",
      full_path,
      lua_tostring(L, -1)
    );

    // Remove error message from the stack
    lua_pop(L, 1);
  }

  log_memory_usage("After executing Lua script from file");

  lua_close(L);

  log_memory_usage("After lua_close");

  ESP_LOGI(TAG, "End of Lua test from file: %s", name);
}

void app_main(void) {
  init_filesystem();

  run_lua_file("main.lua", "Haystat 2");

  ESP_LOGI(TAG, "End of application.");

  while (1) {
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
