include(FetchContent)

FetchContent_Declare(
        cglm
        GIT_REPOSITORY https://github.com/recp/cglm.git
        GIT_TAG        144d1e7c29b3b0c6dede7917a0476cc95248559c # v0.9.6
)
set(CGLM_SHARED OFF)
set(CGLM_STATIC ON)
FetchContent_MakeAvailable(cglm)