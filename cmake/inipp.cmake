include(FetchContent)

FetchContent_Declare(
        inipp
        GIT_REPOSITORY https://github.com/mcmtroffaes/inipp.git
        GIT_TAG        3c1668812026f1a94471b85ac5ab11ab87c43607 # 1.0.13
)

FetchContent_MakeAvailable(inipp)
