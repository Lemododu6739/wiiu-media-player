
#include <malloc.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include <coreinit/cache.h>
#include <coreinit/screen.h>
#include <coreinit/time.h>
#include <coreinit/thread.h>
#include <vpad/input.h>
#include <whb/proc.h>

static void DrawScreen(int screen, int selected, bool activated)
{
    char line[64];

    OSScreenClearBufferEx(screen, 0x0000A000);

    OSScreenPutFontEx(screen, 4, 2, "WiiU Media Player");
    OSScreenPutFontEx(screen, 4, 4, "Lecteur multimedia Wii U");

    OSScreenPutFontEx(screen, 4, 7,
                      "Selectionnez une categorie :");

    snprintf(line, sizeof(line), "%c Videos USB",
             selected == 0 ? '>' : ' ');
    OSScreenPutFontEx(screen, 6, 9, line);

    snprintf(line, sizeof(line), "%c Musique",
             selected == 1 ? '>' : ' ');
    OSScreenPutFontEx(screen, 6, 11, line);

    snprintf(line, sizeof(line), "%c Images",
             selected == 2 ? '>' : ' ');
    OSScreenPutFontEx(screen, 6, 13, line);

    if (activated)
        OSScreenPutFontEx(screen, 4, 17,
                          "Fonction a venir...");
    else
        OSScreenPutFontEx(screen, 4, 17,
                          "A : choisir   B : retour");

    OSScreenPutFontEx(screen, 4, 21, "Version prototype 0.1");
}

int main(void)
{
    WHBProcInit();
    OSScreenInit();

    size_t tvSize = OSScreenGetBufferSizeEx(SCREEN_TV);
    size_t drcSize = OSScreenGetBufferSizeEx(SCREEN_DRC);

    void *tvBuffer = memalign(0x100, tvSize);
    void *drcBuffer = memalign(0x100, drcSize);

    if (!tvBuffer || !drcBuffer)
    {
        free(tvBuffer);
        free(drcBuffer);
        OSScreenShutdown();
        WHBProcShutdown();
        return 1;
    }

    OSScreenSetBufferEx(SCREEN_TV, tvBuffer);
    OSScreenSetBufferEx(SCREEN_DRC, drcBuffer);

    OSScreenEnableEx(SCREEN_TV, true);
    OSScreenEnableEx(SCREEN_DRC, true);

    int selected = 0;
    bool activated = false;
    uint32_t previousButtons = 0;

    while (WHBProcIsRunning())
    {
        VPADStatus status;
        VPADReadError error;

        uint32_t buttons = 0;

        VPADRead(VPAD_CHAN_0, &status, 1, &error);

        if (error == VPAD_READ_SUCCESS)
        {
            buttons = status.hold;

            if ((buttons & VPAD_BUTTON_UP) &&
                !(previousButtons & VPAD_BUTTON_UP))
            {
                selected = (selected + 2) % 3;
                activated = false;
            }

            if ((buttons & VPAD_BUTTON_DOWN) &&
                !(previousButtons & VPAD_BUTTON_DOWN))
            {
                selected = (selected + 1) % 3;
                activated = false;
            }

            if ((buttons & VPAD_BUTTON_A) &&
                !(previousButtons & VPAD_BUTTON_A))
            {
                activated = true;
            }

            if ((buttons & VPAD_BUTTON_B) &&
                !(previousButtons & VPAD_BUTTON_B))
            {
                activated = false;
            }
        }

        previousButtons = buttons;

        DrawScreen(SCREEN_TV, selected, activated);
        DrawScreen(SCREEN_DRC, selected, activated);

        DCFlushRange(tvBuffer, tvSize);
        DCFlushRange(drcBuffer, drcSize);

        OSScreenFlipBuffersEx(SCREEN_TV);
        OSScreenFlipBuffersEx(SCREEN_DRC);

        OSSleepTicks(OSMillisecondsToTicks(50));
    }

      free(tvBuffer);
    free(drcBuffer);

    OSScreenShutdown();
    WHBProcShutdown();
