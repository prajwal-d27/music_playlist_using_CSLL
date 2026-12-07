#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct song {
    char title[100];
    char artist[100];
    int duration_sec;
    struct song *next;
};
typedef struct song *SONG;

struct playlist {
    SONG start;
    SONG current;
    int count;
};
typedef struct playlist *PLAYLIST;

PLAYLIST create_playlist() {
    PLAYLIST pl = (PLAYLIST)malloc(sizeof(struct playlist));
    if (pl == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    pl->start = NULL;
    pl->current = NULL;
    pl->count = 0;
    return pl;
}

SONG create_song(char title[], char artist[], int duration_sec) {
    SONG temp = (SONG)malloc(sizeof(struct song));
    if (temp == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    strncpy(temp->title, title, sizeof(temp->title) - 1);
    temp->title[sizeof(temp->title) - 1] = '\0';
    strncpy(temp->artist, artist, sizeof(temp->artist) - 1);
    temp->artist[sizeof(temp->artist) - 1] = '\0';
    temp->duration_sec = duration_sec;
    temp->next = NULL;
    return temp;
}

void trim_newline(char str[]) {
    int len = (int)strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[len - 1] = '\0';
        len--;
    }
}

void format_duration(int total_sec, char buf[]) {
    int mins = total_sec / 60;
    int secs = total_sec % 60;
    sprintf(buf, "%d:%02d", mins, secs);
}

void add_song(PLAYLIST pl, char title[], char artist[], int duration_sec) {
    SONG temp = create_song(title, artist, duration_sec);

    if (pl->start == NULL) {
        pl->start = temp;
        pl->current = temp;
        temp->next = temp;
    } else {
        SONG cur = pl->start;
        while (cur->next != pl->start) {
            cur = cur->next;
        }
        cur->next = temp;
        temp->next = pl->start;
    }
    pl->count++;
    printf("Added: \"%s\" by %s\n", temp->title, temp->artist);
}

void queue_next_song(PLAYLIST pl, char title[], char artist[], int duration_sec) {
    SONG temp = create_song(title, artist, duration_sec);

    if (pl->start == NULL) {
        pl->start = temp;
        pl->current = temp;
        temp->next = temp;
    } else {
        if (pl->current == NULL) {
            pl->current = pl->start;
        }
        temp->next = pl->current->next;
        pl->current->next = temp;
    }
    pl->count++;
    printf("Queued next after \"%s\": \"%s\" by %s\n",
           pl->current->title, temp->title, temp->artist);
}

void delete_song(PLAYLIST pl, char title[]) {
    if (pl->start == NULL) {
        printf("Playlist is empty.\n");
        return;
    }

    int matches = 0;
    SONG cur = pl->start;
    do {
        if (strcmp(cur->title, title) == 0) {
            matches++;
        }
        cur = cur->next;
    } while (cur != pl->start);

    if (matches == 0) {
        printf("Song \"%s\" not found.\n", title);
        return;
    }

    char target_artist[100];
    int check_artist = 0;
    if (matches > 1) {
        printf("Multiple songs named \"%s\" found:\n", title);
        cur = pl->start;
        do {
            if (strcmp(cur->title, title) == 0) {
                printf(" - %s\n", cur->artist);
            }
            cur = cur->next;
        } while (cur != pl->start);
        printf("Enter artist name to delete: ");
        if (fgets(target_artist, sizeof(target_artist), stdin) == NULL) {
            return;
        }
        trim_newline(target_artist);
        check_artist = 1;
    }

    SONG prev = pl->start;
    while (prev->next != pl->start) {
        prev = prev->next;
    }

    cur = pl->start;
    int visited = 0;
    while (visited < pl->count) {
        int title_match = (strcmp(cur->title, title) == 0);
        int artist_match = (!check_artist || strcmp(cur->artist, target_artist) == 0);

        if (title_match && artist_match) {
            if (pl->count == 1) {
                pl->start = NULL;
                pl->current = NULL;
            } else {
                prev->next = cur->next;
                if (cur == pl->start) {
                    pl->start = cur->next;
                }
                if (cur == pl->current) {
                    pl->current = cur->next;
                }
            }
            printf("Deleted: \"%s\" by %s\n", cur->title, cur->artist);
            free(cur);
            pl->count--;
            return;
        }
        prev = cur;
        cur = cur->next;
        visited++;
    }

    printf("No song matching \"%s\" by \"%s\" found.\n", title, target_artist);
}

void play_next(PLAYLIST pl) {
    if (pl->start == NULL) {
        printf("Playlist is empty.\n");
        return;
    }
    if (pl->current == NULL) {
        pl->current = pl->start;
    } else {
        pl->current = pl->current->next;
    }
    char dur_buf[16];
    format_duration(pl->current->duration_sec, dur_buf);
    printf("Now Playing: \"%s\" - %s [%s]%s\n",
           pl->current->title,
           pl->current->artist,
           dur_buf,
           (pl->current == pl->start) ? " (Wrapped to START)" : "");
}

void display_playlist(PLAYLIST pl) {
    if (pl->start == NULL) {
        printf("Playlist is empty.\n");
        return;
    }

    printf("\n--- Circular Playlist (%d songs) ---\n", pl->count);
    SONG cur = pl->start;
    int idx = 1;
    do {
        char dur_buf[16];
        format_duration(cur->duration_sec, dur_buf);
        printf("%d. \"%s\" - %s [%s]", idx, cur->title, cur->artist, dur_buf);
        if (cur == pl->start) {
            printf(" [START]");
        }
        if (cur == pl->current) {
            printf(" [CURRENT]");
        }
        printf(" -> next: \"%s\"\n", cur->next->title);
        cur = cur->next;
        idx++;
    } while (cur != pl->start);
    printf("------------------------------------\n");
}

void free_playlist(PLAYLIST pl) {
    if (pl == NULL) {
        return;
    }
    if (pl->start != NULL) {
        SONG cur = pl->start->next;
        while (cur != pl->start) {
            SONG nxt = cur->next;
            free(cur);
            cur = nxt;
        }
        free(pl->start);
    }
    free(pl);
}

int main() {
    PLAYLIST pl = create_playlist();

    add_song(pl, "Believer", "Imagine Dragons", 204);
    add_song(pl, "Ordinary", "Alex Warren", 186);
    add_song(pl, "Unstoppable", "Sia", 217);

    int choice = 0;
    char title[100];
    char artist[100];
    char line[64];
    int duration_sec = 0;

    while (1) {
        printf("\n=== Music Playlist Manager (CSLL) ===\n");
        printf("1. Add Song\n");
        printf("2. Queue Next Song\n");
        printf("3. Delete Song\n");
        printf("4. Play Next Song\n");
        printf("5. Display Playlist\n");
        printf("6. Exit\n");
        printf("Enter choice: ");

        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }
        choice = atoi(line);

        if (choice == 1 || choice == 2) {
            printf("Enter song title: ");
            if (fgets(title, sizeof(title), stdin) == NULL) {
                break;
            }
            trim_newline(title);

            printf("Enter artist name: ");
            if (fgets(artist, sizeof(artist), stdin) == NULL) {
                break;
            }
            trim_newline(artist);

            printf("Enter duration (seconds): ");
            if (fgets(line, sizeof(line), stdin) == NULL) {
                break;
            }
            duration_sec = atoi(line);
            if (duration_sec <= 0) {
                duration_sec = 180;
            }

            if (choice == 1) {
                add_song(pl, title, artist, duration_sec);
            } else {
                queue_next_song(pl, title, artist, duration_sec);
            }
        } else if (choice == 3) {
            printf("Enter song title to delete: ");
            if (fgets(title, sizeof(title), stdin) == NULL) {
                break;
            }
            trim_newline(title);
            delete_song(pl, title);
        } else if (choice == 4) {
            play_next(pl);
        } else if (choice == 5) {
            display_playlist(pl);
        } else if (choice == 6) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    free_playlist(pl);
    return 0;
}
