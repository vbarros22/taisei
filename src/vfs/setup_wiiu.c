/*
 * This software is licensed under the terms of the MIT License.
 * See COPYING for further information.
 * ---
 * Copyright (c) 2011-2019, Lukas Weber <laochailan@web.de>.
 * Copyright (c) 2012-2019, Andrei Alexeyev <akari@taisei-project.org>.
 * Wii U: the data and what the game writes live on the SD card.
 */

#include "setup.h"

#include "util/stringops.h"

/*
 * Like vfs_setup_res_syspath(), without the data folder itself in "res":
 * only the packages in it. With the folder in the union, and on top, every
 * resource lookup first asked the SD card for a loose file (and its .zst
 * variant) that isn't there. Each such stat takes milliseconds on the Wii U
 * and the loader threads queue on the filesystem lock, so entering a stage
 * stalled for seconds, a few hundred small files at about 100 ms each.
 */
static void vfs_setup_res_packages_only(const char *res_path) {
	log_info("Resource path: %s (packages only)", res_path);

	vfs_create_union_mountpoint("res");

	if(!vfs_mount_syspath("res-dir", res_path, VFS_SYSPATH_MOUNT_READONLY)) {
		log_fatal("Failed to mount '%s': %s", res_path, vfs_get_error());
	}

	vfs_load_packages("res-dir", "res");
	vfs_unmount("res-dir");
}

static void vfs_setup_onsync(CallChainResult ccr) {
	const char *program_dir = wiiu_get_program_dir();
	// The game data is copied to data/ next to the log (see wiiu/README.md).
	char *res_path = strfmt("%s/data", program_dir);
	char *storage_path = strfmt("%s/storage", program_dir);
	char *cache_path = strfmt("%s/cache", program_dir);

	VfsSetupFixedPaths paths = {
		.res_path = res_path,
		.storage_path = storage_path,
		.cache_path = cache_path,
	};

	vfs_setup_res_packages_only(paths.res_path);
	vfs_setup_storage_syspath(paths.storage_path);
	vfs_setup_cache_syspath(paths.cache_path);

	free(res_path);
	free(storage_path);
	free(cache_path);

	vfs_setup_onsync_done(ccr);
}

VFS_SETUP_SYNCING(vfs_setup_onsync)
