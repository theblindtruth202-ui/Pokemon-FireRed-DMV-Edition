/*
 * Pokémon FireRed DMV Edition: headless mGBA boot smoke test.
 * Build on Ubuntu: cc -std=c11 -O2 -Wall -Wextra -o dmv_mgba_smoke \
 *                    tools/dmv_mgba_smoke.c -lmgba
 * Usage: dmv_mgba_smoke path/to/pokefirered.gba report-directory
 *
 * This checks that libmgba can load and advance a ROM and emit screenshots.
 * It does NOT assert correct dialogue, saves, event flags or story progression.
 * All ROMs remain on the ephemeral CI runner and are never uploaded.
 */
#include <mgba/core/core.h>
#include <mgba-util/vfs.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int capture(struct mCore *core, const char *dir, const char *name)
{
    char filename[1024];
    int n = snprintf(filename, sizeof filename, "%s/%s.png", dir, name);
    if (n < 0 || (size_t)n >= sizeof filename) {
        fprintf(stderr, "Screenshot path too long\n");
        return 0;
    }
    struct VFile *file = VFileOpen(filename, O_CREAT | O_TRUNC | O_WRONLY);
    if (!file) {
        perror(filename);
        return 0;
    }
    int ok = mCoreTakeScreenshotVF(core, file);
    file->close(file);
    if (!ok) fprintf(stderr, "mGBA screenshot failed: %s\n", filename);
    else printf("SCREENSHOT %s\n", filename);
    return ok;
}

static void frames(struct mCore *core, unsigned count, unsigned keys)
{
    core->setKeys(core, keys);
    for (unsigned i = 0; i < count; ++i)
        core->runFrame(core);
    core->setKeys(core, 0);
}

int main(int argc, char **argv)
{
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <gba-rom> <existing-output-folder>\n", argv[0]);
        return 2;
    }

    struct mCore *core = mCoreFind(argv[1]);
    if (!core) {
        fprintf(stderr, "Cannot identify compatible game ROM\n");
        return 3;
    }
    if (!core->init(core)) {
        fprintf(stderr, "Failed to initialize mGBA core\n");
        return 4;
    }
    mCoreInitConfig(core, NULL);

    if (!mCoreLoadFile(core, argv[1])) {
        fprintf(stderr, "mGBA could not load game ROM\n");
        mCoreConfigDeinit(&core->config);
        core->deinit(core);
        return 5;
    }

    unsigned width = 0, height = 0;
    core->baseVideoSize(core, &width, &height);
    if (!width || !height || width > 1024 || height > 1024) {
        fprintf(stderr, "Invalid video dimensions: %ux%u\n", width, height);
        mCoreConfigDeinit(&core->config);
        core->deinit(core);
        return 6;
    }
    mColor *video = calloc((size_t)width * height, sizeof *video);
    if (!video) {
        fprintf(stderr, "Out of memory for video buffer\n");
        mCoreConfigDeinit(&core->config);
        core->deinit(core);
        return 7;
    }

    core->setVideoBuffer(core, video, width);
    core->reset(core);

    /* FireRed's intro/title timing varies; these are screenshot checkpoints,
       not assertions that a specific story screen has appeared. */
    frames(core, 180, 0);
    int ok = capture(core, argv[2], "boot_180");
    frames(core, 420, 0);
    ok &= capture(core, argv[2], "title_600");
    frames(core, 4, 1u << 3);  /* START */
    frames(core, 120, 0);
    ok &= capture(core, argv[2], "after_start");
    frames(core, 4, 1u << 0);  /* A */
    frames(core, 240, 0);
    ok &= capture(core, argv[2], "after_a");

    printf("ROM=%s FRAMES=%u VIDEO=%ux%u SCREENSHOT_STATUS=%s\n",
           argv[1], 968u, width, height, ok ? "success" : "failure");

    free(video);
    mCoreConfigDeinit(&core->config);
    core->deinit(core);
    return ok ? 0 : 8;
}
