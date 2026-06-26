#include "tpkg.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * tpkg - tiny teskum package manager
 * -----------------------------------
 * Author: gervaty
 * License: GNU General Public License v3.0
 *
 * This file is part of tpkg.
 * Copyright (c) 2026, Teskum Researches
 */

#define INSTALLED_DB "/var/lib/tpkg/installed"

bool package_installed(Package package) {
    FILE *fp = fopen(INSTALLED_DB, "r");
    if (fp == NULL) {
        printf("tpkg: cannot open %s\n", INSTALLED_DB);
        return false;
    }

    char buffer[256];
    while (fgets(buffer, sizeof(buffer), fp)) {
        buffer[strcspn(buffer, "\n")] = '\0';
        if (strcmp(buffer, package.name) == 0) {
            fclose(fp);
            return true;
        }
    }

    fclose(fp);
    return false;
}

bool unregister_package(Package package) {
    FILE *original = fopen(INSTALLED_DB, "r");
    FILE *tmp = fopen("/tmp/tpkg_installed", "w");
    if (!original || !tmp) {
        perror("fopen");
        return false;
    }

    char line[1024];
    while (fgets(line, sizeof(line), original)) {
        line[strcspn(line, "\n")] = '\0';
        if (strcmp(line, package.name) != 0) {
            fputs(line, tmp);
            fputc('\n', tmp);
        }
    }

    fclose(original);
    fclose(tmp);

    if (remove(INSTALLED_DB) != 0) {
        perror("remove");
        return false;
    }

    if (rename("/tmp/tpkg_installed", INSTALLED_DB) != 0) {
        perror("rename");
        return false;
    }

    return true;
}

bool register_package(Package package) {
    FILE *fp = fopen(INSTALLED_DB, "a");
    if (fp == NULL) {
        printf("tpkg: cannot open %s\n", INSTALLED_DB);
        return false;
    }

    fprintf(fp, "%s\n", package.name);
    fclose(fp);
    return true;
}

CommandArgs parse_action(int argc, char *argv[]) {
    CommandArgs command = {0};

    if (strcmp(argv[1], "install") == 0) {
        command.action = ACTION_INSTALL;
    } else if (strcmp(argv[1], "remove") == 0) {
        command.action = ACTION_REMOVE;
    }

    command.count = 0;

    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "--force") == 0) {
            command.force = true;
        } else if (strcmp(argv[i], "-y") == 0) {
            command.yes = true;
        } else {
            if (command.count < MAX_PACKAGES) {
                Package pkg = {0};
                strncpy(pkg.name, argv[i], sizeof(pkg.name) - 1);
                pkg.name[sizeof(pkg.name) - 1] = '\0';
                command.packages[command.count++] = pkg;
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

        if (package_installed(command.packages[i])) {
            if (!command.force) {
                printf("Package %s is already installed\n",
                       command.packages[i].name);
                continue;
            }
        }

        printf("Installing %s...\n", command.packages[i].name);
        register_package(command.packages[i]);

        // to be implemented
    }

    return 0;
}

int remove_package(CommandArgs command) {
    (void)command;
    printf("Remove packages is not implemented yet.\n");
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("usage: %s action argument\n", argv[0]);
        return 1;
    }

    CommandArgs cmd = parse_action(argc, argv);

    switch (cmd.action) {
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
