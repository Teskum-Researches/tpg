#include <stdio.h>
#include <string.h>
#include <../include/tpg.h>

/*
 * tpg - tiny teskum package manager
 * -----------------------------------
 * Author: gervaty
 * License: GNU General Public License v3.0
 *
 * This file is part of tpg.
 * Copyright (c) 2026, Teskum Researches
 */

bool package_istalled(char *pkgname) {
	FILE *fp;
	if ((fp = fopen("/var/lib/tpg/installed", "a")) == NULL) {
		printf("tpg: cannot open /var/lib/tpg/installed\n");
		return false;
	} else {
		char buffer[256];
		while(fgets(buffer, 256, fp)) {
			buffer[strcspn(buffer, "\n")] = '\0';
			if (strcmp(buffer, pkgname) == 0) {
				fclose(fp);
				return true;
			}
		}
		fclose(fp);
		return false;
	}
}

bool register_package(char *pkgname) {
	FILE *fp;
	if ((fp = fopen("/var/lib/tpg/installed", "a")) == NULL) {
		printf("tpg: cannot open /var/lib/tpg/installed\n");
		return false;
	} else {
		fprintf(fp, "%s\n", pkgname);
		fclose(fp);
		return true;
	}
}

InstallArgs parse_install(int argc, char *argv[]) {
    InstallArgs cmd = {0};

    cmd.count = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--force") == 0) {
            cmd.force = 1;
        }
        else if (strcmp(argv[i], "-y") == 0) {
            cmd.yes = 1;
        }
        else {
            if (cmd.count < MAX_PACKAGES) {
                cmd.packages[cmd.count++] = argv[i];
            }
        }
    }

    return cmd;
}

int install(InstallArgs args) {
	if (args.count == 0) {
		printf("What do you want to install?\n");
		return 1;
	}
	if (!args.yes) {
		printf("Install these packages? (y/n): ");
		char yes = 'n';
		scanf(" %c", &yes);
		if (yes == 'n') {
			return 1;
		}
	}
	for (int i = 0; i < args.count; i++) {
		char *pkgname = args.packages[i];

		if (package_istalled(pkgname)) {
			if (!args.force){
				printf("Package %s is already installed\n", pkgname);
				continue;
			}
		}

		printf("Installing %s...\n", pkgname);
		register_package(pkgname);

		// to be implemented
	}

	return 0;
}

int main(int argc, char *argv[]) {
	if (argc < 2) {
		printf("usage: %s action argument\n", argv[0]);
		return 1;
	}

	char *command = argv[1];
	if (strcmp(command, "install") == 0) {
		InstallArgs cmd = parse_install(argc, argv);
		install(cmd);
	}

	return 0;
}
