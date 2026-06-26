#include <stdio.h>
#include <string.h>
#include <../include/tpkg.h>

/*
 * tpkg - tiny teskum package manager
 * -----------------------------------
 * Author: gervaty
 * License: GNU General Public License v3.0
 *
 * This file is part of tpkg.
 * Copyright (c) 2026, Teskum Researches
 */

bool package_istalled(char *pkgname) {
	FILE *fp;
	if ((fp = fopen("/var/lib/tpkg/installed", "a")) == NULL) {
		printf("tpkg: cannot open /var/lib/tpkg/installed\n");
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

bool unregister_package(char *pkgname) {
	FILE *original = fopen("/var/lib/tpkg/installed", "r");
	FILE *tmp = fopen("/tmp/tpkg_installed", "w");
	if (!original || !tmp) {
		perror("fopen");
		return false;
	}
	char line[1024];
	while (fgets(line, sizeof(line), original)) {
		if (strcmp(line, pkgname) != 0) {
			fputs(line, tmp);
		}
	}

	fclose(original);
	fclose(tmp);

	remove("/var/lib/tpkg/installed");
	rename("/tmp/tpkg_installed", "/var/lib/tpkg/installed");

}

bool register_package(char *pkgname) {
	FILE *fp;
	if ((fp = fopen("/var/lib/tpkg/installed", "a")) == NULL) {
		printf("tpkg: cannot open /var/lib/tpkg/installed\n");
		return false;
	} else {
		fprintf(fp, "%s\n", pkgname);
		fclose(fp);
		return true;
	}
}

CommandArgs parse_action(int argc, char *argv[]) {
    CommandArgs command = {0};

	if (strcmp(argv[1], "install") == 0) {
		command.action = ACTION_INSTALL;
	} else if (strcmp(argv[1], "remove") == 0) {
		command.action = ACTION_REMOVE;
	}

    command.count = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--force") == 0) {
            command.force = 1;
        }
        else if (strcmp(argv[i], "-y") == 0) {
            command.yes = 1;
        }
        else {
            if (command.count < MAX_PACKAGES) {
                command.packages[command.count++] = argv[i];
            }
        }
    }

    return command;
}

int install_package(CommandArgs command) {
	if (command.count == 0) {
		printf("What do you want to install?\n");
		return 1;
	}
	if (!command.yes) {
		printf("Install these packages? (y/n): ");
		char yes = 'n';
		scanf(" %c", &yes);
		if (yes == 'n') {
			return 1;
		}
	}
	for (int i = 0; i < command.count; i++) {
		char *pkgname = command.packages[i];

		if (package_istalled(pkgname)) {
			if (!command.force){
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
	
	CommandArgs cmd = parse_action(argc, argv);

	switch (cmd.action)
	{
	case ACTION_INSTALL:
		if (install_package(cmd) != 0) {
			printf("Something went wrong");
		}
		break;
	
	case ACTION_REMOVE:
		if (remove_package(cmd) != 0) {
			printf("Something went wrong");
		}
		break;

	default:
		printf("tpkg: unknown action");
		break;
	}

	return 0;
}
