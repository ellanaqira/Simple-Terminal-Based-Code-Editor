
/* ----- [Includes] ----- */
#define _DEFAULT_SOURCE
#define _BSD_SOURCE
#define _GNU_SOURCE

#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

/* ----- [Defines] ----- */
/*-- Defines --*/
#define SCTR_VERSION "0.0.1"
#define SCTR "SECTOR - Simple Text Editor"
#define MADE_BY "Made by Ellan Aqira"
#define SCTR_IS_OPEN_SOURCE "SECTOR is open source"
#define HOW_TO_EXIT "type  :Ctrl + Q     to exit"

/*-- fg colors --*/
#define FG_DEFAULT			39
#define FG_BLACK			30
#define FG_RED				31
#define FG_GREEN			32
#define FG_YELLOW			33
#define FG_BLUE				34
#define FG_MAGENTA			35
#define FG_CYAN				36
#define FG_LIGHT_GRAY		37
#define FG_DARK_GRAY		90
#define FG_LIGHT_RED		91
#define FG_LIGHT_GREEN		92
#define FG_LIGHT_YELLOW		93
#define FG_LIGHT_BLUE		94
#define FG_LIGHT_MAGENTA	95
#define FG_LIGHT_CYAN		96
#define FG_WHITE			97

/*-- bg colors --*/
#define BG_DEFAULT			49
#define BG_BLACK			40
#define BG_RED				41
#define BG_GREEN			42
#define BG_YELLOW			43
#define BG_BLUE				44
#define BG_MAGENTA			45
#define BG_CYAN				46
#define BG_LIGHT_GRAY		47
#define BG_DARK_GRAY		100
#define BG_LIGHT_RED		101
#define BG_LIGHT_GREEN		102
#define BG_LIGHT_YELLOW		103
#define BG_LIGHT_BLUE		104
#define BG_LIGHT_MAGENTA	105
#define BG_LIGHT_CYAN		106
#define BG_WHITE			107

#define STRINGIFY(x) #x
#define TOSTRING(x) STRINGIFY(x)

/* ----- [appearance] ----- */
#define TAB_STOP 4
#define QUIT_TIMES 1
#define DIRTY_FLAG "(modified)"

#define FG_EDITOR_COLOR TOSTRING(FG_LIGHT_CYAN)
#define BG_EDITOR_COLOR TOSTRING(BG_BLUE)

/*-- top border --*/
#define TOP_LEFT_CORNER "🮨"
#define FG_TOP_LEFT_CORNER_COLOR TOSTRING(FG_LIGHT_YELLOW)
#define BG_TOP_LEFT_CORNER_COLOR TOSTRING(BG_BLACK)

#define TOP_BORDER "═"
#define FG_TOP_BORDER_COLOR TOSTRING(FG_LIGHT_YELLOW)
#define BG_TOP_BORDER_COLOR TOSTRING(BG_BLACK)

#define TOP_RIGHT_CORNER "🮩"
#define FG_TOP_RIGHT_CORNER_COLOR TOSTRING(FG_LIGHT_YELLOW)
#define BG_TOP_RIGHT_CORNER_COLOR TOSTRING(BG_BLACK)

/*-- left border --*/
#define LEFT_BORDER "│"
#define FG_LEFT_BORDER_COLOR TOSTRING(FG_LIGHT_YELLOW)
#define BG_LEFT_BORDER_COLOR TOSTRING(BG_BLACK)

/*-- right border --*/
#define RIGHT_BORDER "│"
#define FG_RIGHT_BORDER_COLOR TOSTRING(FG_LIGHT_YELLOW)
#define BG_RIGHT_BORDER_COLOR TOSTRING(BG_BLACK)

/*-- bottom border --*/
#define BOTTOM_LEFT_CORNER "🮩"
#define FG_BOTTOM_LEFT_CORNER_COLOR TOSTRING(FG_LIGHT_YELLOW)
#define BG_BOTTOM_LEFT_CORNER_COLOR TOSTRING(BG_BLACK)

#define BOTTOM_BORDER "═"
#define FG_BOTTOM_BORDER_COLOR TOSTRING(FG_LIGHT_YELLOW)
#define BG_BOTTOM_BORDER_COLOR TOSTRING(BG_BLACK)

#define BOTTOM_RIGHT_CORNER "🮨"
#define FG_BOTTOM_RIGHT_CORNER_COLOR TOSTRING(FG_LIGHT_YELLOW)
#define BG_BOTTOM_RIGHT_CORNER_COLOR TOSTRING(BG_BLACK)

#define FG_STATUS_BAR_COLOR TOSTRING(FG_BLUE)
#define BG_STATUS_BAR_COLOR TOSTRING(BG_CYAN)
#define FG_ROW_STATUS_COLOR TOSTRING(FG_WHITE)
#define BG_ROW_STATUS_COLOR TOSTRING(BG_RED)

#define FG_STATUS_MSG_COLOR TOSTRING(FG_BLACK)
#define BG_STATUS_MSG_COLOR TOSTRING(BG_WHITE)

#define STATUS_MSG_LEFT_BORDER "╰═["
#define FG_STATUS_MSG_LEFT_BORDER_COLOR TOSTRING(FG_WHITE)
#define BG_STATUS_MSG_LEFT_BORDER_COLOR TOSTRING(BG_BLACK)
#define STATUS_MSG_RIGHT_BORDER "]═╯"
#define FG_STATUS_MSG_RIGHT_BORDER_COLOR TOSTRING(FG_WHITE)
#define BG_STATUS_MSG_RIGHT_BORDER_COLOR TOSTRING(BG_BLACK)

#define CTRL_KEY(k) ((k) & 0x1f)
#define ABUF_INIT {NULL, 0};
#define WELCOME_MSG_MAXBUF 64

enum editorKey {
	BACKSPACE = 127,
	ARROW_UP = 1000,
	ARROW_LEFT,
	ARROW_DOWN,
	ARROW_RIGHT,
	DELETE_KEY,
	HOME_KEY,
	END_KEY,
	PAGE_UP,
	PAGE_DOWN
};

/* ----- [ Data ] ----- */
/*-- Editor Row --*/
typedef struct editorRow {
	int size;
	int render_size;
	char *characters;
	char *render;
} editorRow;
/*-- Editor Configuration --*/
struct editorConfig {
	int cursorX, cursorY;
	int renderX;
	int rowOffset;
	int colOffset;
	int screenrows;
	int screencols;
	int numrows;
	editorRow *row;
	int dirty;
	char *filename;
	char filetype[32];
	char status_msg[80];
	time_t status_msg_time;
	struct termios OrigTermSet;
};
struct editorConfig Editor;
/*-- Append Buffer --*/
struct appendBuffer {
	char *buf;
	int len;
};

/* ----- [ Functions Declaration ] ----- */
/*-- Terminal --*/
void die(const char *s);
void disableRawMode();
void enableRawMode();
int editorReadKey();
int getCursorPosition(int *rows, int *cols);
int getWindowSize(int *rows, int *cols);
/*-- Row Operations --*/
int editorRowCxToRx(editorRow *row, int cursorX);
void editorUpdateRow(editorRow *row);
void editorInsertRow(int at, char *s, size_t len);
void editorFreeRow(editorRow *row);
void editorDelRow(int at);
void editorRowInsertChar(editorRow *row, int at, int c);
void editorRowAppendString(editorRow *row, char *s, size_t len);
void editorRowDelChar(editorRow *row, int at);
/*-- Editor Operations  --*/
void editorInsertChar(int c);
void editorInsertNewline();
void editorDelChar(void);
/*-- File I/O --*/
char *editorRowsToString(int *buflen);
void editorOpen(char *name_of_the_file);
void editorSave(void);
/*-- Append Buffer --*/
void abAppend(struct appendBuffer *buffer, const char *s, int length);
void abFree(struct appendBuffer *buffer);
/*-- Output --*/
void editorAddMessage(struct appendBuffer *buffer, char *message, int messageLen);
void editorScroll();

void editorDrawTopBorder(struct appendBuffer * buffer);
void editorDrawLeftBorder(struct appendBuffer * buffer);
void editorDrawRows(struct appendBuffer *buffer);
void editorDrawRightBorder(struct appendBuffer * buffer);
void editorDrawBottomBorder(struct appendBuffer *buffer);

void editorDrawStatusBar(struct appendBuffer *buffer);
void editorDrawMessageBar(struct appendBuffer *buffer);
void editorSetStatusMessage(const char *fmt, ...);
void editorRefreshScreen();
/*-- Input --*/
char *editorPrompt(char *prompt);
void editorMoveCursor(int key);
void editorProcessKeypress();
/*-- Init --*/
void initEditor();


int main(int argc, char *argv[]) {
	enableRawMode();
	initEditor();
	if (argc >= 2) {
		editorOpen(argv[1]);
	}

	editorSetStatusMessage("HELP: Ctrl+S = save | Ctrl+Q = quit");

	while (1) {
		if (getWindowSize(&Editor.screenrows, &Editor.screencols) == -1) die("getWindowSize");
		Editor.screenrows -= 4;
		Editor.screencols -= 1;

		editorRefreshScreen();
		editorProcessKeypress();
	}

	return 0;
}

/* ----- [ Functions Definition ] ----- */
/*-- Terminal --*/
void die(const char *s) {
	perror(s);
	exit(1);
}

void disableRawMode() {
	if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &Editor.OrigTermSet) == -1) die("tcsetattr");    // apply the original settings of terminal

	write(STDOUT_FILENO, "\x1b[?1049l", 8); // restore cursor position and disable alternative buffer
	printf("row = %d + 4 = %d\r\n", Editor.screenrows, Editor.screenrows + 4);
	printf("col = %d + 1 = %d\r\n", Editor.screencols, Editor.screencols + 1);
	printf("cursorX = %d\r\n", Editor.cursorX);
	printf("cursorY = %d\r\n", Editor.cursorY);
	printf("numrows = %d\r\n", Editor.numrows);
	printf("row size = %d\r\n", Editor.row[0].size);
}

void enableRawMode() {
	// get the current settings of terminal and store it at Editor.OrigTerSet struct
	if (tcgetattr(STDIN_FILENO, &Editor.OrigTermSet) == -1) die("tcgetattr");

	// copy the original terminal settings to ModifTermSet struct
	struct termios ModifTermSet = Editor.OrigTermSet;
	// change the original settings of terminal through ModifTermSet struct to enable raw mode
	ModifTermSet.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
	ModifTermSet.c_oflag &= ~(OPOST);
	ModifTermSet.c_cflag |= (CS8);
	ModifTermSet.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
	ModifTermSet.c_cc[VMIN] = 0;
	ModifTermSet.c_cc[VTIME] = 1;

	if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &ModifTermSet) == -1) die("tcsetattr");  // apply the changes to terminal

	write(STDOUT_FILENO, "\x1b[?1049h", 8); // save cursor position and enable alternative buffer

	atexit(disableRawMode); // call disableRawMode when the program terminates normally
}

int editorReadKey() {
	int nread;
	char c;
	while ((nread = read(STDIN_FILENO, &c, 1)) != 1) {
		if (nread == -1 && errno != EAGAIN) die("read");
	}

	if (c == '\x1b') {
		// pressing arrow key producing "ESC [ (A/B/C/D)"
		// ESC ("\x1b") is already stored at c
		// "[" and "A"/"B"/"C"/"D" remain and are waiting to be read
		char escapeSeq[3];

		// try to read "[" and store it at escapeSeq[0]
		if (read(STDIN_FILENO, &escapeSeq[0], 1) != 1) return '\x1b';
		// try to read "A"/"B"/"C"/"D" and store it at escapeSeq[1]
		if (read(STDIN_FILENO, &escapeSeq[1], 1) != 1) return '\x1b';

		/* ESC [ sequences. */
		if (escapeSeq[0] == '[') {
			if (escapeSeq[1] >= '0' && escapeSeq[1] <= '9') {
				if (read(STDIN_FILENO, &escapeSeq[2], 1) != 1) return '\x1b';
				if (escapeSeq[2] == '~') {
					switch (escapeSeq[1]) {
						case '1': return HOME_KEY;
						case '3': return DELETE_KEY;
						case '4': return END_KEY;
						case '5': return PAGE_UP;
						case '6': return PAGE_DOWN;
						case '7': return HOME_KEY;
						case '8': return END_KEY;
					}

				/* preventing '~' to get feed into the 'c' variable when
				 * pressing F5, F6, F7, F8, F9, F10, F11, or F12 keys */
				} else {
					char clear_extra;
					read(STDIN_FILENO, &clear_extra, 1);
				}
			} else {
				switch (escapeSeq[1]) {
					case 'A': return ARROW_UP;
					case 'B': return ARROW_DOWN;
					case 'C': return ARROW_RIGHT;
					case 'D': return ARROW_LEFT;
					case 'F': return END_KEY;
					case 'H': return HOME_KEY;
				}
			}

		/* ESC O sequences. */
		} else if (escapeSeq[0] == 'O') {
			switch (escapeSeq[1]) {
				case 'F': return END_KEY;
				case 'H': return HOME_KEY;
			}
		}

		return '\x1b';
	} else {
		return c;
	}
}

int getCursorPosition(int *rows, int *cols) {
	char buff[32];
	size_t i = 0;
	// n = Requests and reports the general status,
	// with parameter 6 to report cursor's active position,
	// and then send the cursor position reply to standard input.
	if (write(STDOUT_FILENO, "\x1b[6n", 4) != 4) return -1;

	// the reply that stored in standard inpus is an escape sequence
	// for example, "/x1b 40;141R"
	while (i < sizeof(buff)-1) {
		// store the cursor position to buff  without the "R"
		if(read(STDIN_FILENO, &buff[i], 1) != 1) break;
		if(buff[i] == 'R') break;
		i++;
	}
	buff[i] = '\0';

	if (buff[0] != '\x1b' || buff[1] != '[') return -1;
	if (sscanf(&buff[2], "%d;%d", rows, cols) != 2) return -1;

	return 0;
}

int getWindowSize(int *rows, int *cols) {
	struct winsize winsz;

	// ioctl() isn’t guaranteed to be able to request the window size on all systems,
	// so we are going to provide a fallback method of getting the window size.
	if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &winsz) == -1 || winsz.ws_col == 0) {
		// move the cursor right and downward until hit the margin
		if (write(STDOUT_FILENO, "\x1b[999C\x1b[999B" , 12) != 12) return -1;
		return getCursorPosition(rows, cols);
	} else {
		*cols = winsz.ws_col;
		*rows = winsz.ws_row;
		return 0;
	}
}

/*-- Row Operations --*/
int editorRowCxToRx(editorRow *row, int cursorX) {
	int renderX = 0;
	int j;

	for (j=0; j<cursorX; j++) {
		if (row->characters[j] == '\t') {
			renderX += (TAB_STOP - 1) - (renderX % TAB_STOP);
		}
		renderX++;
	}
	return renderX;
}

void editorUpdateRow(editorRow *row) {
	int num_of_tabs = 0;
	for (int i=0; i < row->size; i++) {
		if (row->characters[i] == '\t') {
			num_of_tabs++;
		}
	}

	free(row->render);
	// row->size already counts 1 for each tab, so we multiply the number of tabs by (TAB_STOP-1)
	//and add that to row->size to get the maximum amount of memory we’ll need for the rendered row
	row->render = malloc(row->size + (num_of_tabs*(TAB_STOP-1)) + 1);

	int i;
	int index = 0;
	for (i=0; i < row->size; i++) {
		if (row->characters[i] == '\t') {
			row->render[index] = ' ';
			index++;
			while (index % TAB_STOP != 0) {
				row->render[index] = ' ';
				index++;
			}
		} else {
			row->render[index] = row->characters[i];
			index++;
		}
	}
	row->render[index] = '\0';
	row->render_size = index;
}

void editorInsertRow(int at, char *s, size_t len) {
	if (at < 0 || at > Editor.numrows) return;

	Editor.row = realloc(Editor.row, sizeof(editorRow) * (Editor.numrows + 1));

	/* move the content start from 'at' line to the last line
	down by 1 so it leave an empty line at 'Editor.row[at]' */
	memmove(&Editor.row[at + 1], &Editor.row[at], sizeof(editorRow) * (Editor.numrows - at));

	/* put the 's' into the 'Editor.row[at]' */
	Editor.row[at].size = len;
	Editor.row[at].characters = malloc(len + 1);
	memcpy(Editor.row[at].characters, s, len);
	Editor.row[at].characters[len] = '\0';

	Editor.row[at].render_size = 0;
	Editor.row[at].render = NULL;
	editorUpdateRow(&Editor.row[at]);

	Editor.numrows++;
	Editor.dirty++;
}

void editorFreeRow(editorRow *row) {
	free(row->render);
	free(row->characters);
}

void editorDelRow(int at) {
	if (at < 0 || at >= Editor.numrows) return;
	editorFreeRow(&Editor.row[at]);
	memmove(&Editor.row[at], &Editor.row[at + 1], sizeof(editorRow) * (Editor.numrows - at - 1));
	Editor.numrows--;
	Editor.dirty++;
}

void editorRowInsertChar(editorRow *row, int at, int c) {
	if (at < 0 || at > row->size) at = row->size;
	row->characters = realloc(row->characters, row->size + 2); // +2 for the character(c) and null bytes
	memmove(&row->characters[at + 1], &row->characters[at], row->size - at + 1);
	row->size++;
	row->characters[at] = c;
	editorUpdateRow(row);
	Editor.dirty++;
}

void editorRowAppendString(editorRow *row, char *s, size_t len) {
	row->characters = realloc(row->characters, row->size + len + 1);
	memcpy(&row->characters[row->size], s, len);
	row->size += len;
	row->characters[row->size] = '\0';
	editorUpdateRow(row);
	Editor.dirty++;
}

void editorRowDelChar(editorRow *row, int at) {
	if (at < 0 || at >= row->size) return;
	memmove(&row->characters[at], &row->characters[at + 1], row->size - at);
	row->size--;
	editorUpdateRow(row);
	Editor.dirty++;
}

/*-- Editor Operations  --*/
void editorInsertChar(int c) {
	if (Editor.cursorY == Editor.numrows) {
		editorInsertRow(Editor.numrows, "", 0);
	}
	editorRowInsertChar(&Editor.row[Editor.cursorY], Editor.cursorX, c);
	Editor.cursorX++;
}

void editorInsertNewline() {
	if (Editor.cursorX == 0) {
		editorInsertRow(Editor.cursorY, "", 0);
	} else {
		editorRow *row = &Editor.row[Editor.cursorY];
		editorInsertRow(Editor.cursorY + 1, &row->characters[Editor.cursorX], row->size - Editor.cursorX);
		row = &Editor.row[Editor.cursorY]; //  reassign the row pointer, because editorInsertRow() calls realloc()
		row->size = Editor.cursorX; // truncate the current row's contents by setting its size to the position of the cursor
		row->characters[row->size] = '\0';
		editorUpdateRow(row);
	}
	Editor.cursorY++;
	Editor.cursorX = 0;
}

void editorDelChar(void) {
	if (Editor.cursorY == Editor.numrows) return;
	if (Editor.cursorX == 0 && Editor.cursorY == 0) return;

	editorRow *row = &Editor.row[Editor.cursorY];
	if (Editor.cursorX > 0) {
		editorRowDelChar(row, Editor.cursorX - 1);
		Editor.cursorX--;
	} else {
		Editor.cursorX = Editor.row[Editor.cursorY - 1].size;
		editorRowAppendString(&Editor.row[Editor.cursorY - 1], row->characters, row->size);
		editorDelRow(Editor.cursorY);
		Editor.cursorY--;
	}
}

/*-- File I/O --*/
char *editorRowsToString(int *buflen) {
	int total_len = 0;
	int i;
	for (i=0; i < Editor.numrows; i++) {
		total_len += Editor.row[i].size + 1;
	}
	*buflen = total_len;

	char *buf = malloc(total_len);
	char *p = buf;
	for (i=0; i < Editor.numrows; i++) {
		memcpy(p, Editor.row[i].characters, Editor.row[i].size);
		p += Editor.row[i].size;
		*p = '\n';
		p++;
	}

	return buf;
}

void editorOpen(char *name_of_the_file) {
	free(Editor.filename);
	Editor.filename = strdup(name_of_the_file);

	FILE *fp = fopen(name_of_the_file, "r");
	if (!fp) die("fopen");

	char *line = NULL;
	size_t lineCapacity = 0;
	ssize_t lineLen;    // lineLen uses ssize_t so it can accept negative values (-1)

	/*
	The while loop works because getline() returns -1 when it gets to the end of the file and there are no more lines to read
	getline function return line length and store each line from 'fp' to pointer 'line'
	Each time the 'getline' function is called, it replaces the line of text in 'line' with a new one.
	*/
	while ((lineLen = getline(&line, &lineCapacity, fp)) != -1) {
		// strip off the newline or carriage return at the end of the line before copying it into our editorRow.
		// editorRow represents one line of text, so there’s no use storing a newline character at the end of each one.
		while (lineLen > 0 && (line[lineLen - 1] == '\n' || line[lineLen - 1] == '\r')) {
			lineLen--;
		}
		editorInsertRow(Editor.numrows, line, lineLen);
	}
	free(line);
	fclose(fp);
	Editor.dirty = 0;
}

void editorSave(void) {
	if (Editor.filename == NULL) {
		Editor.filename = editorPrompt("(ESC to cancel) Save as : %s");
		if (Editor.filename == NULL) {
			editorSetStatusMessage("Save cancelled");
			return;
		}
	}

	int len;
	char *buf = editorRowsToString(&len);

	/* by truncating the file ourselves to the same length as the data we are planning to
	write into it, we are making the whole overwriting operation a little bit safer in case
	the ftruncate() call succeeds but the write() call fails. In that case, the file would
	still contain most of the data it had before. But if the file was truncated completely
	by the open() call with O_TRUNC flag and then the write() failed, you’d end up with all
	of your data lost.*/

	int fd = open(Editor.filename, O_RDWR | O_CREAT, 0644);
	if (fd != -1) {
		if (ftruncate(fd, len) != -1) {
			if (write(fd, buf, len) == len) {
				close(fd);
				free(buf);
				Editor.dirty = 0;
				editorSetStatusMessage("%d bytes written to disk", len);
				return;
			}
		}
		close(fd);
	}

	free(buf);
	editorSetStatusMessage("can't save! I/O error: %s", strerror(errno));
}

/*-- Append Buffer --*/
void abAppend(struct appendBuffer *buffer, const char *s, int length) {
	// resize the memory of buf from struct buffer and store the return at new_buff
	char *new_buff = realloc(buffer->buf, buffer->len + length);

	if (new_buff == NULL) return;   // exit function if new_buff == NULL
	memcpy(&new_buff[buffer->len], s, length);  // copy the s to new_buff at index len
	buffer->buf = new_buff; // store the content of new_buff to buf
	buffer->len += length;  // add previous len with lenght and store it at len

}

void abFree(struct appendBuffer *buffer) {
	free(buffer->buf);
}

/*-- Output --*/
void editorAddMessage(struct appendBuffer *buffer, char *message, int messageLen) {
	// Add "~", a few spaces, and a message to the buffer to be printed out later.
	if (messageLen > Editor.screencols) messageLen = Editor.screencols;
	int padleft = (Editor.screencols - messageLen) / 2;
	int padright = Editor.screencols - (padleft + messageLen);
	if (padleft) {
		editorDrawLeftBorder(buffer);
		abAppend(buffer, "\x1b[" FG_EDITOR_COLOR  ";" BG_EDITOR_COLOR "m", 9);	// set fg and bg color
		abAppend(buffer, "~", 1);

		padleft--;
	}

	while(padleft != 0) {
		abAppend(buffer, " ", 1);
		padleft--;
	}
	abAppend(buffer, message, messageLen);

	while(padright-1 != 0) {
		abAppend(buffer, " ", 1);
		padright--;
	}
	editorDrawRightBorder(buffer);
}

void editorScroll() {
	Editor.renderX = 0;

	if (Editor.cursorY < Editor.numrows) {
		Editor.renderX = editorRowCxToRx(&Editor.row[Editor.cursorY], Editor.cursorX);
	}

	// Handle the scrolling up
	if (Editor.cursorY < Editor.rowOffset) {
		Editor.rowOffset = Editor.cursorY;
	}

	// Handle the scrolling down
	if (Editor.cursorY >= Editor.rowOffset + Editor.screenrows) {
		Editor.rowOffset = (Editor.cursorY - Editor.screenrows) + 1;
	}

	// Handle the scrolling right
	if (Editor.renderX < Editor.colOffset) {
		Editor.colOffset = Editor.renderX;
	}
	// Handle the scrolling left
	if (Editor.renderX >= Editor.colOffset + Editor.screencols) {
		Editor.colOffset = (Editor.renderX - Editor.screencols) + 1;
	}
}

void editorDrawTopBorder(struct appendBuffer * buffer) {
	abAppend(buffer, "\x1b[" FG_TOP_LEFT_CORNER_COLOR ";" BG_TOP_LEFT_CORNER_COLOR "m", 9);
	abAppend(buffer, "" TOP_LEFT_CORNER "", sizeof(TOP_LEFT_CORNER));

	abAppend(buffer, "\x1b[" FG_TOP_BORDER_COLOR ";" BG_TOP_BORDER_COLOR "m", 9);
	for (int i=0; i<= Editor.screencols-2; i++) {
		abAppend(buffer, "" TOP_BORDER "", sizeof(TOP_BORDER));
	}

	abAppend(buffer, "\x1b[" FG_TOP_RIGHT_CORNER_COLOR ";" BG_TOP_RIGHT_CORNER_COLOR "m", 9);
	abAppend(buffer, "" TOP_RIGHT_CORNER "", sizeof(TOP_RIGHT_CORNER));

	abAppend(buffer, "\r\n", 2);
}

void editorDrawLeftBorder(struct appendBuffer * buffer) {
	abAppend(buffer, "\x1b[" FG_LEFT_BORDER_COLOR ";" BG_LEFT_BORDER_COLOR "m" , 9);
	abAppend(buffer, ""LEFT_BORDER"", sizeof(LEFT_BORDER));
	abAppend(buffer, "\x1b[m", 3);
}

void editorDrawRows(struct appendBuffer *buffer) {
	int y;
	for(y=0; y < Editor.screenrows; y++) {
		int filerow = (y + Editor.rowOffset);
		if (filerow >= Editor.numrows) {
			if (Editor.numrows == 0 && y == Editor.screenrows / 3) {
				char ssector[WELCOME_MSG_MAXBUF];
				int ssectorLen = snprintf(ssector, sizeof(ssector), "%s", SCTR);
				editorAddMessage(buffer, ssector, ssectorLen);
			} else if (Editor.numrows == 0 && y == (Editor.screenrows / 3) + 2)	{
				char version[WELCOME_MSG_MAXBUF];
				int versionLen = snprintf(version, sizeof(version), "version %s", SCTR_VERSION);
				editorAddMessage(buffer, version, versionLen);
			} else if (Editor.numrows == 0 && y == (Editor.screenrows / 3) + 3) {
				char madeBy[WELCOME_MSG_MAXBUF];
				int madeByLen = snprintf(madeBy, sizeof(madeBy), "%s", MADE_BY);
				editorAddMessage(buffer, madeBy, madeByLen);
			} else if (Editor.numrows == 0 &&  y == (Editor.screenrows / 3) + 4) {
				char isOpenSource[WELCOME_MSG_MAXBUF];
				int isOpenSourceLen = snprintf(isOpenSource, sizeof(isOpenSource), "%s", SCTR_IS_OPEN_SOURCE);
				editorAddMessage(buffer, isOpenSource, isOpenSourceLen);
			} else if (Editor.numrows == 0 && y == (Editor.screenrows / 3) + 6) {
				char howToExit[WELCOME_MSG_MAXBUF];
				int howToExitLen = snprintf(howToExit, sizeof(howToExit), "%s", HOW_TO_EXIT);
				editorAddMessage(buffer, howToExit, howToExitLen);
			} else {
				editorDrawLeftBorder(buffer);
				abAppend(buffer, "\x1b[" FG_EDITOR_COLOR  ";" BG_EDITOR_COLOR "m", 9);	// set fg and bg color
				abAppend(buffer, "~", 1);

				/* draw right border*/
				for (int i=0; i<(Editor.screencols-2); i++) {
					abAppend(buffer, " ", 1);
				}
				editorDrawRightBorder(buffer);

			}
		} else {
			int len = (Editor.row[filerow].render_size - Editor.colOffset);
			if (len < 0) len = 0;
			if (len > Editor.screencols-1) len = Editor.screencols-1;
			editorDrawLeftBorder(buffer);
			abAppend(buffer, "\x1b[" FG_EDITOR_COLOR  ";" BG_EDITOR_COLOR "m", 9);	// set fg and bg color
			abAppend(buffer, &Editor.row[filerow].render[Editor.colOffset], len);

			/* draw right border*/
			if (len >= (Editor.screencols-1)) {
				editorDrawRightBorder(buffer);
			} else {
				for (int i=0; i<(Editor.screencols - len)-1; i++) {
					abAppend(buffer, " ", 1);
				}
				editorDrawRightBorder(buffer);
			}
		}

		abAppend(buffer, "\x1b[K", 3);  // erase character from the active position to the end of line
		abAppend(buffer, "\r\n", 2);
	}
}

void editorDrawRightBorder(struct appendBuffer * buffer) {
	abAppend(buffer, "\x1b[" FG_RIGHT_BORDER_COLOR ";" BG_RIGHT_BORDER_COLOR "m" , 9);
	abAppend(buffer, ""RIGHT_BORDER"", sizeof(RIGHT_BORDER));
	abAppend(buffer, "\x1b[m", 3);
}

void editorDrawBottomBorder(struct appendBuffer *buffer) {

	abAppend(buffer, "\x1b[" FG_BOTTOM_LEFT_CORNER_COLOR ";" BG_BOTTOM_LEFT_CORNER_COLOR "m", 9);
	abAppend(buffer, "" BOTTOM_LEFT_CORNER "", sizeof(BOTTOM_LEFT_CORNER));

	abAppend(buffer, "\x1b[" FG_BOTTOM_BORDER_COLOR ";" BG_BOTTOM_BORDER_COLOR "m", 9);
	for (int i=0; i <= Editor.screencols-2; i++) {
		abAppend(buffer, "" BOTTOM_BORDER  "", sizeof(BOTTOM_BORDER));
	}

	abAppend(buffer, "\x1b[" FG_BOTTOM_RIGHT_CORNER_COLOR ";" BG_BOTTOM_RIGHT_CORNER_COLOR "m", 9);
	abAppend(buffer, "" BOTTOM_RIGHT_CORNER "", sizeof(BOTTOM_RIGHT_CORNER));

	abAppend(buffer, "\r\n", 2);

}

void editorDrawStatusBar(struct appendBuffer *buffer) {
	char file_status[80], row_status[80];
	int maxlen_of_file_name = 20;
	size_t filename_len = 0;
	int len = 0;
	int rowlen = 0;

	int index_filetype = 0;

	if (Editor.filename != NULL) {
		filename_len = strlen(Editor.filename);

		 for (int i=0; i<(int)filename_len; i++) {
		 		if (Editor.filename[i] == '.') {
		 			while (i<(int)filename_len) {
		 				Editor.filetype[index_filetype] = Editor.filename[i];
		 				i++;
		 				index_filetype++;
		 			}
		 		}
		 	}
		 Editor.filetype[index_filetype] = '\0';
	}

	if (Editor.filename) {
		if ((int)filename_len <= maxlen_of_file_name) {
			len = snprintf(file_status, sizeof(file_status), " %.20s - %d line(s) %s",
				Editor.filename, Editor.numrows, Editor.dirty ? DIRTY_FLAG : "");
		} else {
			/*
			determining the appropriate length for displaying a filename
			so that the total number of characters shown based on the
			format: "%.*s..%s", is equals exactly 20
			*/
			int num_of_periods = 2;
			if (index_filetype >= maxlen_of_file_name) {
				len = snprintf(file_status, sizeof(file_status), " %.17s... - %d line(s) %s",
					Editor.filename, Editor.numrows, Editor.dirty ? DIRTY_FLAG : "");
			} else {
				int len_visible_filename = maxlen_of_file_name - num_of_periods  - index_filetype;
				len = snprintf(file_status, sizeof(file_status), " %.*s..%s - %d line(s) %s",
					len_visible_filename, Editor.filename, Editor.filetype, Editor.numrows, Editor.dirty ? DIRTY_FLAG : "");
			}
		}
	} else {
		len = snprintf(file_status, sizeof(file_status), " [No Name] - %d line(s) %s",
			Editor.numrows, Editor.dirty ? DIRTY_FLAG : "");
	}
	// draw cursor Y position and number of line
	rowlen = snprintf(row_status, sizeof(row_status), " %d/%d ", Editor.cursorY + 1, Editor.numrows);

	if (len > Editor.screencols) len = Editor.screencols;

	abAppend(buffer, "\x1b[" FG_STATUS_BAR_COLOR ";" BG_STATUS_BAR_COLOR "m", 9);
	abAppend(buffer, file_status, len);
	while (len < Editor.screencols+1) {
		if (((Editor.screencols+1) - len) == rowlen) {
			abAppend(buffer, "\x1b[" FG_ROW_STATUS_COLOR ";" BG_ROW_STATUS_COLOR "m", 9);
			abAppend(buffer, row_status, rowlen);
			break;
		} else {
			abAppend(buffer, " ", 1);
			len++;
		}
	}
	abAppend(buffer, "\x1b[m", 3);
	abAppend(buffer, "\r\n", 2);
}

void editorDrawMessageBar(struct appendBuffer *buffer) {
	abAppend(buffer, "\x1b[K", 3);
	abAppend(buffer, "\x1b[" FG_STATUS_MSG_LEFT_BORDER_COLOR ";" BG_STATUS_MSG_LEFT_BORDER_COLOR "m", 9);
	abAppend(buffer, "" STATUS_MSG_LEFT_BORDER "", sizeof(STATUS_MSG_LEFT_BORDER));
	abAppend(buffer, "\x1b[" FG_STATUS_MSG_COLOR ";" BG_STATUS_MSG_COLOR "m", 9);

	abAppend(buffer, " ", 1);
	int message_len = strlen(Editor.status_msg);
	if (message_len > Editor.screencols) message_len = Editor.screencols;
	if (message_len && time(NULL) - Editor.status_msg_time < 5) {
		abAppend(buffer, Editor.status_msg, message_len);
	}
	abAppend(buffer, " ", 1);

	abAppend(buffer, "\x1b[" FG_STATUS_MSG_RIGHT_BORDER_COLOR ";" BG_STATUS_MSG_RIGHT_BORDER_COLOR "m", 9);
	abAppend(buffer, "" STATUS_MSG_RIGHT_BORDER "", sizeof(STATUS_MSG_RIGHT_BORDER));
	abAppend(buffer, "\x1b[m", 3);
}

void editorSetStatusMessage(const char *fmt, ...) {
	va_list arg_ptr;
	va_start(arg_ptr, fmt);
	vsnprintf(Editor.status_msg, sizeof(Editor.status_msg), fmt, arg_ptr);
	va_end(arg_ptr);
	Editor.status_msg_time = time(NULL);
}

void editorRefreshScreen() {
	editorScroll();

	struct appendBuffer add_buffer = ABUF_INIT; // initialize add_buffer.buf to NULL and add_buffer.len to 0

	abAppend(&add_buffer, "\x1b[?25l", 6);  	// makes the cursor invisible
	abAppend(&add_buffer, "\x1b[H", 3);     	// move the cursor to the top-left corner

	editorDrawTopBorder(&add_buffer);
	editorDrawRows(&add_buffer);
	editorDrawBottomBorder(&add_buffer);
	editorDrawStatusBar(&add_buffer);
	editorDrawMessageBar(&add_buffer);

	char buf_cursor[32];
	// set the cursor position
	snprintf(buf_cursor, sizeof(buf_cursor), "\x1b[%d;%dH", (Editor.cursorY - Editor.rowOffset) + 2, (Editor.renderX - Editor.colOffset) + 2);
	abAppend(&add_buffer, buf_cursor, strlen(buf_cursor));

	abAppend(&add_buffer, "\x1b[?25h", 6);  // makes the cursor visible

	write(STDOUT_FILENO, add_buffer.buf, add_buffer.len);   // write all stored character at buf to the screen
	abFree(&add_buffer);
}

/*-- Input --*/
char *editorPrompt(char *prompt) {
	size_t bufsize = 64;
	char *buf = malloc(bufsize);

	size_t buflen = 0;
	buf[0] = '\0';

	while (1) {
		editorSetStatusMessage(prompt, buf);
		editorRefreshScreen();

		int c = editorReadKey();
		if (c == DELETE_KEY || c == CTRL_KEY('h') || c == BACKSPACE) {
			if (buflen != 0) buf[--buflen] = '\0';
		} else if (c == '\x1b') {
			editorSetStatusMessage("");
			free(buf);
			return NULL;
		} else if (c == '\r') {
			if (buflen != 0) {
				editorSetStatusMessage("");
				return buf;
			}
		} else if (!iscntrl(c) && c < 128){
			if (buflen == bufsize - 1) {
				bufsize *= 2;
				buf = realloc(buf, bufsize);
			}
			buf[buflen++] = c;
			buf[buflen] = '\0';
		}
	}
}

void editorMoveCursor(int key) {
	editorRow *currentRow;
	// check if the cursor's vertical position is outside the existing rows
	if (Editor.cursorY >= Editor.numrows) {
		currentRow = NULL;
	} else {
		currentRow = &Editor.row[Editor.cursorY];
	}

	switch (key) {
		case ARROW_UP:
			if (Editor.cursorY != 0) {
				Editor.cursorY--;
			}
			break;
		case ARROW_LEFT:
			if (Editor.cursorX != 0) {
				Editor.cursorX--;
			// allow the user to press ← at the beginning of the line to move to the end of the previous line
			} else if (Editor.cursorY > 0) {
				Editor.cursorY--;
				Editor.cursorX = Editor.row[Editor.cursorY].size;
			}
			break;
		case ARROW_DOWN:
			if (Editor.cursorY < Editor.numrows) {
				Editor.cursorY++;
			}
			break;
		case ARROW_RIGHT:
			if (currentRow && Editor.cursorX < currentRow->size) {
				Editor.cursorX++;
			// allow the user to press → at the end of a line to go to the beginning of the next line
			} else if (currentRow && Editor.cursorX == currentRow->size) {
				Editor.cursorY++;
				Editor.cursorX = 0;
			}
			break;
	}

	// check if the cursor's vertical position is outside the existing rows
	if (Editor.cursorY >= Editor.numrows) {
		currentRow = NULL;
	} else {
		currentRow = &Editor.row[Editor.cursorY];
	}

	// prevent the cursor to move past the end of line when moving the cursor
	// to the end of a long line, then moving it down to the next shorter line
	int rowlen = 0;
	if (currentRow != NULL) {
		rowlen = currentRow->size;
	}

	if (Editor.cursorX > rowlen) {
		Editor.cursorX = rowlen;
	}
}
void editorProcessKeypress() {
	static int quit_times = QUIT_TIMES;

	int c = editorReadKey();

	switch(c) {
		case '\r':
			editorInsertNewline();
			break;

		case CTRL_KEY('q'):
			if (Editor.dirty != 0 && quit_times > 0) {
				editorSetStatusMessage("WARNING! Save the changes? (Ctrl+S = save | Ctrl+Q = quit)");
				quit_times--;
				return;
			}
			write(STDOUT_FILENO, "\x1b[2J", 4);
			write(STDOUT_FILENO, "\x1b[H", 3);
			exit(0);
			break;

		case CTRL_KEY('s'):
			editorSave();
			break;

		case HOME_KEY:
			Editor.cursorX = 0;
			break;
		case END_KEY:
			if (Editor.cursorY < Editor.numrows) {
				Editor.cursorX = Editor.row[Editor.cursorY].size;
			}
			break;

		case BACKSPACE:
		case CTRL_KEY('h'):
		case DELETE_KEY:
			if (c == DELETE_KEY) editorMoveCursor(ARROW_RIGHT);
			editorDelChar();
			break;

		case PAGE_UP:
		case PAGE_DOWN:
			{
				if (c == PAGE_UP) {
					Editor.cursorY = Editor.rowOffset;
				} else if (c == PAGE_DOWN) {
					Editor.cursorY = Editor.rowOffset + Editor.screenrows - 1;
					if (Editor.cursorY > Editor.numrows) Editor.cursorY = Editor.numrows;
				}

				int times = Editor.screenrows;
				while (times--) {
					if (c == PAGE_UP) {
						editorMoveCursor(ARROW_UP);
					} else if (c == PAGE_DOWN) {
						editorMoveCursor(ARROW_DOWN);
					}
				}
			}
			break;

		case ARROW_UP:
		case ARROW_LEFT:
		case ARROW_DOWN:
		case ARROW_RIGHT:
			editorMoveCursor(c);
			break;

		case CTRL_KEY('l'):
		case '\x1b':
			break;

		default:
			editorInsertChar(c);
			break;
	}

	quit_times = QUIT_TIMES;
}

/*-- Init --*/
void initEditor() {
	// pass the value of screen rows and cols to Editor struct;
	Editor.cursorX = 0;
	Editor.cursorY = 0;
	Editor.renderX = 0;
	Editor.rowOffset = 0;
	Editor.colOffset = 0;
	Editor.numrows = 0;
	Editor.row = NULL;
	Editor.dirty = 0;
	Editor.filename = NULL;
	Editor.filetype[0] = '\0';
	Editor.status_msg[0] = '\0';
	Editor.status_msg_time = 0;

	if (getWindowSize(&Editor.screenrows, &Editor.screencols) == -1) die("getWindowSize");
	Editor.screenrows -= 4;
	Editor.screencols -= 1;
}
