#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <ctype.h>

int main(int argc, char** argv) {

    if (argc < 3) {
        exit(1);
    }

    int fd_in = open(argv[1], O_RDONLY);

    if (fd_in == -1) {
        exit(1);
    }

    int fd_out = open(argv[2], O_WRONLY | O_TRUNC);
    if (fd_out == -1) {
        close(fd_in); 
        exit(1);
    }

    char current_read[1024];
    char current_write[1024];
    while (1) {
        int status = read(fd_in, current_read, 1024);
        if (status == -1) {
            close(fd_in);
            close(fd_out);
            exit(1);
        }

        if (status == 0) {
            break;
        }

        int pos = 0;
        for (int i = 0; i < status; ++i) {
            if (!isdigit(current_read[i])) {
                current_write[pos++] = current_read[i];
            }
        }
        int written = 0;
        while (written != pos) {
            int write_status = write(fd_out, current_write + written, pos - written);
            if (write_status == -1) {
                close(fd_in);
                close(fd_out);
                exit(1);
            }
            written += write_status;
        }
    }

    close(fd_in);
    close(fd_out);

    return 0;
}