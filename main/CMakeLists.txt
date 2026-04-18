idf_component_register(SRCS "hello_world_main.c" "indicator.c"
                   INCLUDE_DIRS "."
                   PRIV_REQUIRES spi_flash driver
                   REQUIRES adcDemo
            )