idf_component_register(
  SRCS "main.c"
  PRIV_REQUIRES esp_psram esp_wifi nvs_flash spi_flash vfs
  INCLUDE_DIRS ""
)
