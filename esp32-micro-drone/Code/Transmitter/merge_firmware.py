Import("env")

APP_BIN = "$BUILD_DIR/${PROGNAME}.bin"
MERGED_BIN = "$BUILD_DIR/${PROGNAME}_0x00.bin"
BOARD_CONFIG = env.BoardConfig()


def merge_bin(source, target, env):
    flash_images = env.Flatten(env.get("FLASH_EXTRA_IMAGES", [])) + [
        env.subst("$ESP32_APP_OFFSET"),
        env.subst(APP_BIN),
    ]

    cmd = [
        env.subst("$PYTHONEXE"),
        env.subst("$OBJCOPY"),
        "--chip",
        BOARD_CONFIG.get("build.mcu", "esp32"),
        "merge_bin",
        "--flash_size",
        BOARD_CONFIG.get("upload.flash_size", "4MB"),
        "-o",
        env.subst(MERGED_BIN),
    ]
    cmd.extend(flash_images)
    env.Execute(cmd)


env.AddPostAction(APP_BIN, merge_bin)

# Keep upload to the normal bootloader/firmware flow; the merge step only creates
# the combined binary for debugging or manual flashing.
