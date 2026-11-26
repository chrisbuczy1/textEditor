#include "insertMode.h"
#include "test.h"

void insertMode(editor *user) {
    // while user doesn't input esc
    while (user->keySequence[0] != ESC && user->keySequenceLen != 1) {
        
        // if user presses key that sends multiple bytes
        read(STDIN_FILENO, &(user->keySequence[0]), 1);

        if (user->keySequence[0] == ESC) {
            user->keySequenceLen++;
            user->insertCList[ESC](user);
        }

        // otherwise, insert the character
        else {
            if (user->insertCList[(int) user->keySequence[0]] != NULL) user->insertCList[(int) user->keySequence[0]](user);
            else {
                insertChar(user);
            }
        }
        
        
    }

    memset(user->keySequence, '\0', sizeof(user->keySequence));
}

void insertChar(editor *user) {
    int ypos = user->ypos;
    int xpos = user->xpos;
    line *current = &user->file.lines[ypos];

    if (current->length >= current->capacity) createGap(user);

    if (user->keySequence[0] == '\n') insertNewLine(user);

    else {
        current->data[user->gap.gapStart++] = user->keySequence[0];
        moveRight(user);
        current->length++;
        
        redrawLine(user);
    }
    
}

void insertNewLine(editor *user) {
    int ypos = user->ypos;
    user->file.lines[ypos].data[user->gap.gapStart++] = '\n';

    line *newLines = realloc(user->file.lines, ++user->file.numLines * sizeof(line));
    if (newLines == NULL) return;

    // shift all lines past new line down one
    user->file.lines = newLines;
    for (int i = user->file.numLines; i >= user->ypos; i--) {
        user->file.lines[i] = user->file.lines[i - 1];
    }

    memcpy(user->file.lines[ypos + 1].data, 
        &(user->file.lines[ypos].data[user->gap.gapEnd]), 
        user->file.lines[ypos].capacity - user->gap.gapEnd);
    
    for (int i = 0; i < user->file.numLines; i++) {
        redrawLine(user);
        user->ypos++;
    }
    
}

// void delChar(editor *user) {
//     int ypos = user->ypos;
//     int xpos = user->xpos;
//     line *current = &user->file.lines[ypos];

//     if (current->length <= 1) {
//         user->file.lines[ypos].data[xpos--] = NULL;
//         current->capacity++;
//         current->length++;
//     }
    

//     redrawLine(user);
// }

void setInsertCommands(editor *user) {

    // arrow key movement
    user->insertCList[37] = moveLeft;
    user->insertCList[38] = moveUp;
    user->insertCList[39] = moveRight;
    user->insertCList[40] = moveDown;
    user->insertCList[ESC] = parseKeySequence;
}