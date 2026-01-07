#include <unistd.h>     // read, write, close
#include <fcntl.h>      // open
#include <sys/stat.h>   // file permissions
#include <stdlib.h>     // exit
#include <string.h>     // strlen

#define BUFFER_SIZE 4096

/* Write error message to stderr */
void error_msg(const char *msg) {
    write(STDERR_FILENO, msg, strlen(msg));
}

/* Write info message to stdout */
void info_msg(const char *msg) {
    write(STDOUT_FILENO, msg, strlen(msg));
}

int main(int argc, char *argv[]) {
    int src_fd, dst_fd;
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read, bytes_written;
    char answer;

    /* Validate number of arguments */
    if (argc != 3) {
        error_msg("Error: Exactly two arguments required (source, destination)\n");
        exit(1);
    }

    /* Open source file */
    src_fd = open(argv[1], O_RDONLY);
    if (src_fd < 0) {
        error_msg("Error: Cannot open source file\n");
        exit(1);
    }

    /* Check if destination file exists */
    if (access(argv[2], F_OK) == 0) {
        info_msg("Destination file already exists. Overwrite? (y/n): ");

        while (1) {
            if (read(STDIN_FILENO, &answer, 1) <= 0) {
                error_msg("Error: Failed to read user input\n");
                close(src_fd);
                exit(1);
            }

            if (answer == 'y') {
                break;
            } else if (answer == 'n') {
                info_msg("\nCopy canceled by user.\n");
                close(src_fd);
                exit(0);
            } else {
                info_msg("\nPlease enter y or n: ");
            }
        }
    }

    /* Open destination file */
    dst_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dst_fd < 0) {
        error_msg("Error: Cannot open destination file\n");
        close(src_fd);
        exit(1);
    }

    /* Copy loop */
    while ((bytes_read = read(src_fd, buffer, BUFFER_SIZE)) > 0) {
        bytes_written = write(dst_fd, buffer, bytes_read);
        if (bytes_written != bytes_read) {
            error_msg("Error: Write failed\n");
            close(src_fd);
            close(dst_fd);
            exit(1);
        }
    }

    if (bytes_read < 0) {
        error_msg("Error: Read failed\n");
        close(src_fd);
        close(dst_fd);
        exit(1);
    }

    /* Close files */
    close(src_fd);
    close(dst_fd);

    info_msg("File copied successfully\n");
    return 0;
}
