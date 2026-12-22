add_library(MyLibrary STATIC
        file_explorer.h
        file_explorer.c
)

target_compile_features(MyLibrary PUBLIC
        cxx_std_23
)