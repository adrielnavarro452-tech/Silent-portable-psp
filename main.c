/*
 * Silent Reflections Portable — PSP native bootstrap
 * Pre-Alpha 0.1
 *
 * The playable first-person slice is in ../web_demo/index.html.
 * Native PSP rendering and full gameplay are not complete yet.
 */
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>

PSP_MODULE_INFO("SilentReflections", 0, 0, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);
PSP_HEAP_SIZE_KB(2048);

static int running = 1;
static int scene = 0;

int exit_callback(int arg1, int arg2, void *common) {
    (void)arg1; (void)arg2; (void)common;
    running = 0;
    return 0;
}
int callback_thread(SceSize args, void *argp) {
    (void)args; (void)argp;
    int cbid = sceKernelCreateCallback("Exit Callback", exit_callback, NULL);
    sceKernelRegisterExitCallback(cbid);
    sceKernelSleepThreadCB();
    return 0;
}
static void setup_callbacks(void) {
    int thid = sceKernelCreateThread("callback_thread", callback_thread,
        0x11, 0xFA0, 0, 0);
    if (thid >= 0) sceKernelStartThread(thid, 0, 0);
}

int main(void) {
    setup_callbacks();
    pspDebugScreenInit();
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    while (running) {
        SceCtrlData pad;
        sceCtrlReadBufferPositive(&pad, 1);
        pspDebugScreenSetXY(0, 0);
        pspDebugScreenSetTextColor(0x00D8D4C4);
        pspDebugScreenPrintf("SILENT REFLECTIONS PORTABLE\n");
        pspDebugScreenSetTextColor(0x008C948B);
        pspDebugScreenPrintf("PRE-ALPHA 0.1 // PSP NATIVE BOOTSTRAP\n\n");
        pspDebugScreenSetTextColor(0x00D8D4C4);

        if (scene == 0) {
            pspDebugScreenPrintf("DECEMBER 25 // 11:47 PM\n\n");
            pspDebugScreenPrintf("You are home. The television is on.\n");
            pspDebugScreenPrintf("Outside, a siren begins to howl.\n\n");
            pspDebugScreenPrintf("Press X to continue.\n");
            if (pad.Buttons & PSP_CTRL_CROSS) scene = 1;
        } else if (scene == 1) {
            pspDebugScreenPrintf("EMERGENCY BROADCAST\n\n");
            pspDebugScreenPrintf("A VIRAL OUTBREAK HAS BEEN CONFIRMED.\n");
            pspDebugScreenPrintf("AN ESTIMATED 90%% OF THE LOCAL\n");
            pspDebugScreenPrintf("POPULATION IS INFECTED.\n\n");
            pspDebugScreenPrintf("Press X to acknowledge.\n");
            if (pad.Buttons & PSP_CTRL_CROSS) scene = 2;
        } else {
            pspDebugScreenPrintf("FIRST NIGHT\n\n");
            pspDebugScreenPrintf("The native renderer is the next milestone.\n");
            pspDebugScreenPrintf("Playable first-person slice:\n");
            pspDebugScreenPrintf("web_demo/index.html\n\n");
            pspDebugScreenPrintf("Press START to return to title.\n");
            if (pad.Buttons & PSP_CTRL_START) scene = 0;
        }
        if (pad.Buttons & PSP_CTRL_SELECT) running = 0;
        sceDisplayWaitVblankStart();
    }
    sceKernelExitGame();
    return 0;
}
