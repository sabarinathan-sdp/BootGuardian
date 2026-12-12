idf_component_register(
    SRCS "main.c" "boot_guardian.c" "bg_score.c" "oled.c"
    INCLUDE_DIRS "."
    EMBED_TXTFILES "config_public_key.pem"
    REQUIRES
        app_update
        bootloader_support
        driver
        efuse
        esp_partition
        esp_timer
        json
        mbedtls
        nvs_flash
)
