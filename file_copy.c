#include <fcntl.h>    // For open() and O_ flags 
#include <unistd.h>   // For read(), write(), close(), and access() 
#include <sys/stat.h> // For file permissions and status 

#define BUFFER_SIZE 4096 // Optimal buffer size matching page size for efficiency 

int main(int argc, char *argv[]) {
    //  Argument validation: Ensure exactly two arguments (source and destination) 
    if (argc != 3) {
        const char *usage = "Usage: ./file_copy <source> <destination>\n";
        write(STDERR_FILENO, usage, 40); // Error message to stderr 
        return 1;
    }

    char *src_path = argv[1];
    char *dest_path = argv[2];

    //  Open source file: Read-only mode 
    int src_fd = open(src_path, O_RDONLY);
    if (src_fd < 0) {
        // Handle cases where source file doesn't exist or no permissions 
        const char *err = "Error: Could not open source file.\n";
        write(STDERR_FILENO, err, 35);
        return 1;
    }

    //  Overwrite Protection: Check if destination file already exists 
    if (access(dest_path, F_OK) == 0) {
        char response;
        const char *prompt = "Target file already exists. Overwrite? (y/n): ";
        write(STDOUT_FILENO, prompt, 46);
        
        // Wait for valid user input (y or n) 
        while (read(STDIN_FILENO, &response, 1) > 0) {
            if (response == 'n' || response == 'N') {
                const char *cancel = "Copy cancelled by user.\n";
                write(STDOUT_FILENO, cancel, 24); // Message exactly as required 
                close(src_fd);
                return 0; 
            }
            if (response == 'y' || response == 'Y') break; // Proceed with copy 
            
            // Re-prompt if input is invalid 
            if (response != '\n') {
                write(STDOUT_FILENO, prompt, 46);
            }
        }
    }

    // Open destination file: Write-only, create if missing, truncate if exists 
    int dest_fd = open(dest_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest_fd < 0) {
        const char *err_dest = "Error: Could not create destination file.\n";
        write(STDERR_FILENO, err_dest, 42);
        close(src_fd);
        return 1;
    }

    // Efficient Copy Loop: Minimize system calls using a buffer
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    // Read as much data as possible in one call until EOF
    while ((bytes_read = read(src_fd, buffer, BUFFER_SIZE)) > 0) {
        // Ensure all bytes read are written to the destination 
        if (write(dest_fd, buffer, bytes_read) != bytes_read) {
            const char *err_write = "Error: Failed to write data.\n";
            write(STDERR_FILENO, err_write, 29);
            break;
        }
    }

    // Cleanup: Close file descriptors 
    close(src_fd);
    close(dest_fd);

    return 0;
}