#include "typedefs.h"
#include "common.h"
#include "enums.h"
#include "main.h"
#include <string.h>
#include "main/glob.h"
#include "main/gamemain.h"
#include "outgame/title.h"
#include "os/system.h"
#include "os/eeiop/eeiop.h"
#include "os/eeiop/eese.h"
#include "graphics/mov/movie.h"
#include "graphics/graph2d/tim2_new.h"
#include "graphics/graph2d/g2d_main.h"
#include "graphics/graph3d/sgdma.h"
#include "graphics/graph3d/gra3d.h"
#include "os/eeiop/adpcm/ea_cmd.h"
#include "mikupan/rendering/mikupan_renderer.h"
#include "mikupan/rendering/mikupan_profiler.h"

#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include "iop/adpcm/iopadpcm.h"
#include "iop/iopmain.h"
#include "mikupan/mikupan_config.h"
#include "mikupan/debug/mikupan_logging_c.h"
#include "mikupan/io/mikupan_controller.h"
#include "mikupan/io/mikupan_file_c.h"
#include "mikupan/gs/mikupan_texture_manager_c.h"
#include "mikupan/ui/mikupan_ui.h"
#include "os/eeiop/se_cmd.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <mikupan/mikupan_memory.h>
#include <sce/libpad.h>
#include <mikupan/mikupan_framelimiter.h>

static int mikupan_game_initialized = 0;
static int mikupan_missing_data_prompted = 0;
static char mikupan_missing_data_file[256] = "";
static int mikupan_focus_paused = 0;
MikuPan_FrameLimiter frame_limiter;

/* Game sound device (sdk/sce/libsd.cpp). Declared here because voice.h pulls
 * in IOP headers that clash with the EE ones. */
extern SDL_AudioDeviceID audio_dev;

/* Freeze the whole game while the window is unfocused (F1 > Settings >
 * Display > Pause When Unfocused). No game frame runs, so the game state is
 * untouched; only the audio devices and the frame clocks need care. */
static void MikuPan_SetFocusPaused(int paused)
{
    if (paused == mikupan_focus_paused)
    {
        return;
    }

    if (paused
        && (!mikupan_game_initialized
            || !mikupan_configuration.audio.pause_on_focus_loss))
    {
        return;
    }

    mikupan_focus_paused = paused;

    if (paused)
    {
        if (audio_dev != 0)
        {
            SDL_PauseAudioDevice(audio_dev);
        }
    }
    else
    {
        if (audio_dev != 0)
        {
            SDL_ResumeAudioDevice(audio_dev);
        }

        /* Start timing afresh instead of treating the pause as a late frame. */
        MikuPan_FrameLimiter_Reset(&frame_limiter);
    }

    MikuPan_MovieSetPaused(paused);

    info_log(paused ? "Paused: window lost focus" : "Resumed: window focused");
}

static int MikuPan_TryInitializeGame(void)
{
    char missing_file[sizeof(mikupan_missing_data_file)] = "";

    if (mikupan_game_initialized)
    {
        return 1;
    }

    if (!MikuPan_HasRequiredDataFiles(missing_file, sizeof(missing_file)))
    {
        if (strcmp(mikupan_missing_data_file, missing_file) != 0)
        {
            strncpy(mikupan_missing_data_file, missing_file,
                    sizeof(mikupan_missing_data_file) - 1);
            mikupan_missing_data_file[sizeof(mikupan_missing_data_file) - 1] =
                '\0';
            mikupan_missing_data_prompted = 0;
        }

        if (!mikupan_missing_data_prompted)
        {
            MikuPan_RequestDataFolderSelection(mikupan_missing_data_file);
            mikupan_missing_data_prompted = 1;
        }

        return 0;
    }

    mikupan_missing_data_file[0] = '\0';
    mikupan_missing_data_prompted = 0;

    /// GAME LOGIC ///
    InitSystem();
    InitGameFirst();
    mikupan_game_initialized = 1;
    return 1;
}

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    SDL_AppResult result = MikuPan_Init();
    if (result != SDL_APP_CONTINUE)
    {
        return result;
    }

    MikuPan_InitPs2Memory();

    MikuPan_TryInitializeGame();

    MikuPan_FrameLimiter_Init(&frame_limiter, 60.0);

    return result;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT)
    {
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    }

    if (event->type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED)
    {
        MikuPan_UpdateWindowSize(event->window.data1, event->window.data2);
    }

    if (event->type == SDL_EVENT_WINDOW_FOCUS_LOST)
    {
        MikuPan_SetFocusPaused(1);
    }

    if (event->type == SDL_EVENT_WINDOW_FOCUS_GAINED)
    {
        MikuPan_SetFocusPaused(0);
    }

    if (event->type == SDL_EVENT_GAMEPAD_REMOVED)
    {
        scePadPortOpen(0, 0 ,0);
    }

    if (event->type == SDL_EVENT_GAMEPAD_ADDED)
    {
        scePadPortOpen(0, 0 ,0);
    }

    MikuPan_ControllerProcessEvent(event);
    MikuPan_ProcessEventUi(event);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    if (mikupan_focus_paused)
    {
        /* Events still arrive; the focus event resumes the game. */
        SDL_Delay(50);
        return SDL_APP_CONTINUE;
    }

    MikuPan_ServiceMissingDataFolderDialog();

    MikuPan_Clear();

    /* Phase timers for MIKUPAN_PERF_DIAG (0 = off, and then they cost a branch). */
    Uint64 perf_t0 = MikuPan_PerfTimeBegin();
    MikuPan_StartFrameUi();
    MikuPan_LegacyMouseBeginFrame();

    MikuPan_FlushTextureCache();
    MikuPan_PerfTimeEnd(MIKUPAN_PERF_TIME_PHASE_UI, perf_t0);

    if (!mikupan_game_initialized)
    {
        MikuPan_TryInitializeGame();
        if (!mikupan_game_initialized)
        {
            MikuPan_DrawMissingDataUi(mikupan_missing_data_file);
            MikuPan_EndFrame();
            return SDL_APP_CONTINUE;
        }
    }
    
    if (!SoftResetChk())
    {
        perf_t0 = MikuPan_PerfTimeBegin();
        const int movie_playing = PlayMpegEvent();
        MikuPan_PerfTimeEnd(MIKUPAN_PERF_TIME_PHASE_MOVIE, perf_t0);

        if (!movie_playing)
        {
            perf_t0 = MikuPan_PerfTimeBegin();
            EiMain();
            GameMain();
            MikuPan_PerfTimeEnd(MIKUPAN_PERF_TIME_PHASE_GAME, perf_t0);

            perf_t0 = MikuPan_PerfTimeBegin();
            CheckDMATrans();
            sceGsSyncPath(0, 0);
            vfunc();
            MikuPan_PerfTimeEnd(MIKUPAN_PERF_TIME_PHASE_DMA, perf_t0);

            perf_t0 = MikuPan_PerfTimeBegin();
            DrawAll2DMes_P2();
            MikuPan_PerfTimeEnd(MIKUPAN_PERF_TIME_PHASE_2D, perf_t0);

            perf_t0 = MikuPan_PerfTimeBegin();
            FlushModel(1);
            ClearTextureCache();
            MikuPan_PerfTimeEnd(MIKUPAN_PERF_TIME_PHASE_FLUSH, perf_t0);

            perf_t0 = MikuPan_PerfTimeBegin();
            SeCtrlMain();
            MikuPan_PerfTimeEnd(MIKUPAN_PERF_TIME_PHASE_SE, perf_t0);
        }
        else
        {
            /// Empty the packets for 2D stuff otherwise it crashes
            DrawAll2DMes_P2();
        }
    }
    else
    {
        InitGameFirst();
    }

    /* Resolve finder mouse-look capture once per frame. Runs unconditionally so
     * the cursor is released whenever this frame did not request aiming (movie,
     * menu, soft reset, etc.). */
    MikuPan_FinderMouseUpdate();

    perf_t0 = MikuPan_PerfTimeBegin();
    MikuPan_EndFrame();
    MikuPan_PerfTimeEnd(MIKUPAN_PERF_TIME_PHASE_END, perf_t0);

    MikuPan_FrameLimiter_Wait(&frame_limiter);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    if (mikupan_game_initialized)
    {
        IopShutDown();
    }

    if (result == SDL_APP_SUCCESS)
    {
        MikuPan_ShutDownUi();
    }

    MikuPan_Shutdown();
}

void InitGameFirst()
{
    sys_wrk.reset = 0;
    gra3dInitFirst();
    gra2dInitBG();
    MovieInitWrk();
    realtime_scene_flg = 0;
    sys_wrk.game_mode = GAME_MODE_INIT;
    outgame_wrk.mode = 0;
    outgame_wrk.mode_next = 4;
    memset(&ingame_wrk, 0, sizeof(INGAME_WRK));
    sys_wrk.sreset_ng = 0;
    opening_movie_type = 0;
}

void CallSoftReset()
{
    int lcount = 0;

    SeStopAll();
    InitSe();
    SetIopCmdSm(IC_SE_INIT, 0, 0, 0);
    EAdpcmCmdStop(0, 0, 0);

    sys_wrk.reset = 0;

    SetSysBackColor(0, 0, 0);

    scene_bg_color = 0;

    while (1)
    {
        EiMain();

        if (EAGetRetStat() == ADPCM_STAT_FULL_STOP || EAGetRetStat() == ADPCM_STAT_LOOPEND_STOP)
        {
            EAdpcmCmdInit(1);
            break;
        }

        lcount++;

        if (lcount > 30)
        {
            EAdpcmCmdStop(0, 0, 0);
            lcount = 0;
        }

        vfunc();
    }
}

int SoftResetChk()
{
    if (
        L1_PRESSED() && L2_PRESSED() && R1_PRESSED() &&
        R2_PRESSED() && START_PRESSED() && SELECT_PRESSED()
    )
    {
        sys_wrk.sreset_count += 1;
    }
    else
    {
        sys_wrk.sreset_count = 0;
    }
    
    if (sys_wrk.sreset_ng != 0)
    {
        sys_wrk.sreset_count = 0;
    }

    if (sys_wrk.sreset_count >= 60)
    {
        sys_wrk.reset = 1;
    }
    
    if (sys_wrk.reset == 1)
    {
        sys_wrk.sreset_count = 0;
        CallSoftReset();
        return 1;
    }
    
    return 0;
}
