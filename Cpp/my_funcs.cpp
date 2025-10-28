#include "my_funcs.h"


/*
* Prints every color from "ansi-color-codes.h"
*/
void print_all_colors()
{
    printf(BLK "BLK" reset "\n");
    printf(RED "RED" reset "\n");
    printf(GRN "GRN" reset "\n");
    printf(YEL "YEL" reset "\n");
    printf(BLU "BLU" reset "\n");
    printf(MAG "MAG" reset "\n");
    printf(CYN "CYN" reset "\n");
    printf(WHT "WHT" reset "\n");

    printf(BBLK "BBLK (bold)" reset "\n");
    printf(BRED "BRED (bold)" reset "\n");
    printf(BGRN "BGRN (bold)" reset "\n");
    printf(BYEL "BYEL (bold)" reset "\n");
    printf(BBLU "BBLU (bold)" reset "\n");
    printf(BMAG "BMAG (bold)" reset "\n");
    printf(BCYN "BCYN (bold)" reset "\n");
    printf(BWHT "BWHT (bold)" reset "\n");

    printf(UBLK "UBLK (underline)" reset "\n");
    printf(URED "URED (underline)" reset "\n");
    printf(UGRN "UGRN (underline)" reset "\n");
    printf(UYEL "UYEL (underline)" reset "\n");
    printf(UBLU "UBLU (underline)" reset "\n");
    printf(UMAG "UMAG (underline)" reset "\n");
    printf(UCYN "UCYN (underline)" reset "\n");
    printf(UWHT "UWHT (underline)" reset "\n");

    printf(BLKB "BLKB (background)" reset "\n");
    printf(REDB "REDB (background)" reset "\n");
    printf(GRNB "GRNB (background)" reset "\n");
    printf(YELB "YELB (background)" reset "\n");
    printf(BLUB "BLUB (background)" reset "\n");
    printf(MAGB "MAGB (background)" reset "\n");
    printf(CYNB "CYNB (background)" reset "\n");
    printf(WHTB "WHTB (background)" reset "\n");

    printf(HBLK "HBLK (high intensity)" reset "\n");
    printf(HRED "HRED (high intensity)" reset "\n");
    printf(HGRN "HGRN (high intensity)" reset "\n");
    printf(HYEL "HYEL (high intensity)" reset "\n");
    printf(HBLU "HBLU (high intensity)" reset "\n");
    printf(HMAG "HMAG (high intensity)" reset "\n");
    printf(HCYN "HCYN (high intensity)" reset "\n");
    printf(HWHT "HWHT (high intensity)" reset "\n");

    printf(BHBLK "BHBLK (bold high intensity)" reset "\n");
    printf(BHRED "BHRED (bold high intensity)" reset "\n");
    printf(BHGRN "BHGRN (bold high intensity)" reset "\n");
    printf(BHYEL "BHYEL (bold high intensity)" reset "\n");
    printf(BHBLU "BHBLU (bold high intensity)" reset "\n");
    printf(BHMAG "BHMAG (bold high intensity)" reset "\n");
    printf(BHCYN "BHCYN (bold high intensity)" reset "\n");
    printf(BHWHT "BHWHT (bold high intensity)" reset "\n");
}


/*
*   Use of this function is discouraged, instead use my macro (print_error()).
*   My fprintf wrapper. Works like fprintf but instead it first prints an information message and then the given arguments.
*/
void _print_error_internal(const char *file, int line, const char *format, ...)
{
    time_t t;
    struct tm *tm_info;
    char time_buffer[30];
    char message_buf[1024];   // buffer for formatted args
    va_list args;
    
    
    if(format == NULL)
    {
        fprintf(stderr, RED "[Error]" reset " File %s, line %d: format is NULL\n", __FILE__, __LINE__);
        return;
    }

    // Get the current time
    time(&t);
    tm_info = localtime(&t);

    // Format the time as "[day-month-year hour:minutes:seconds]"
    strftime(time_buffer, sizeof(time_buffer), "[%d-%b-%y %H:%M:%S]", tm_info);
    

    // Format the variable args into message_buf
    va_start(args, format);
    vsnprintf(message_buf, sizeof(message_buf), format, args);
    va_end(args);       // Clean up

    // Print everything in one call
    fprintf(stderr, RED "[ERROR]" reset " %s File: %s, line: %d, %s\n", time_buffer, file, line, message_buf);
}


/*
*   Works like printf but instead it first prints an information message and then the given arguments
*   with the corresponding format.
*/
void print_info(const char *format, ...)
{
    time_t t;
    struct tm *tm_info;
    char time_buffer[30];
    char message_buf[1024];   // buffer for formatted args
    va_list args;
    
    
    if(format == NULL)
    {
        fprintf(stderr, RED"[Error]"reset" in %s, line %d: format is NULL\n", __FILE__, __LINE__);
        return;
    }

    // Get the current time
    time(&t);
    tm_info = localtime(&t);

    // Format the time as "[day-month-year hour:minutes:seconds]"
    strftime(time_buffer, sizeof(time_buffer), "[%d-%b-%y %H:%M:%S]", tm_info);
    

    // Format the variable args into message_buf
    va_start(args, format);
    vsnprintf(message_buf, sizeof(message_buf), format, args);
    va_end(args);       // Clean up

    // Print everything in one call
    printf("[INFO] %s %s\n", time_buffer, message_buf);
}


/*
*   Works like printf but instead it first prints an debug message and then the given arguments
*   with the corresponding format. NOTE: Can be disabled by not defining (or commenting out) the 'DEBUG_ENABLEd' constant.
*/
void print_debug(const char *format, ...)
{
#ifdef DEBUG_ENABLED
    time_t t;
    struct tm *tm_info;
    char time_buffer[30];
    char message_buf[1024];   // buffer for formatted args
    va_list args;
    
    
    if(format == NULL)
    {
        fprintf(stderr, "[Error] in %s, line %d: format is NULL\n", __FILE__, __LINE__);
        return;
    }

    // Get the current time
    time(&t);
    tm_info = localtime(&t);

    // Format the time as "[day-month-year hour:minutes:seconds]"
    strftime(time_buffer, sizeof(time_buffer), "[%d-%b-%y %H:%M:%S]", tm_info);
    

    // Format the variable args into message_buf
    va_start(args, format);
    vsnprintf(message_buf, sizeof(message_buf), format, args);
    va_end(args);       // Clean up

    // Print everything in one call
    printf(MAG "[DEBUG]" reset " %s %s\n", time_buffer, message_buf);
#endif   
}


/*
*   Works like printf but instead it first prints a warning message and then the given arguments
*   with the corresponding format.
*/
void print_warn(const char *format, ...)
{
    time_t t;
    struct tm *tm_info;
    char time_buffer[30];
    char message_buf[1024];   // buffer for formatted args
    va_list args;
    
    
    if(format == NULL)
    {
        fprintf(stderr, RED "[Error]" reset " in %s, line %d: format is NULL\n", __FILE__, __LINE__);
        return;
    }

    // Get the current time
    time(&t);
    tm_info = localtime(&t);

    // Format the time as "[day-month-year hour:minutes:seconds]"
    strftime(time_buffer, sizeof(time_buffer), "[%d-%b-%y %H:%M:%S]", tm_info);
    

    // Format the variable args into message_buf
    va_start(args, format);
    vsnprintf(message_buf, sizeof(message_buf), format, args);
    va_end(args);       // Clean up

    // Print everything in one call
    printf(HYEL "[WARN]" reset " %s %s\n", time_buffer, message_buf);
}


/*
*   Prints "..." and 2 tabs after the given message, leaving space for either "Done" or "Fail". (Might be a useless function but whatever :D )
*/
void print_before_done(const char *format, ...)
{
    va_list args;
    char message_buf[1024];   // buffer for formatted args


    // Format the variable args into message_buf
    va_start(args, format);
    vsnprintf(message_buf, sizeof(message_buf), format, args);
    va_end(args);       // Clean up


    printf("%s...\t\t", message_buf);
}

/*
*   That's it, it just prints "Done.\n" with a green color.
*/
void print_done()
{
    printf(GRN "Done." reset "\n");
}


/*
*   That's it, it just prints "Fail.\n" with a bright red color.
*/
void print_fail()
{
    printf(HRED "Fail." reset "\n");
}

/*
* Prints 100 characters and a newline to create a "barrier" using the given character.
*/
void print_barrier(char c)
{
    char buf[100];

    memset(buf, c, sizeof(buf));
    buf[99] = '\0';

    printf("%s\n", buf);
}


/**
* Malloc wrapper function that includes error checking of a null pointer.
* @return A pointer to a newly allocated memory block just like Malloc would.
*/
void *_MyMalloc_internal(size_t size, const char *file, int line)
{
    void *ptr = malloc(size);
    if(ptr == NULL)
    {
        _print_error_internal(file, line, "Malloc failed.");
        exit(-1);
    }
    return ptr;
}

/**
* Calloc wrapper function that includes error checking of a null pointer.
* @return A pointer to a newly allocated memory block just like calloc would.
*/
void *_MyCalloc_internal(size_t count, size_t size, const char *file, int line)
{
    void *ptr = calloc(count, size);
    if(ptr == NULL)
    {
        _print_error_internal(file, line, "Calloc failed.");
        exit(-1);
    }
    return ptr;
}

/**
* Realloc wrapper function that includes error checking of a null pointer.
* @return A pointer to a newly allocated memory block just like Realloc would.
*/
void *_MyRealloc_internal(void *ptr, size_t size, const char *file, int line)
{
    void *new_ptr = realloc(ptr, size);
    if(new_ptr == NULL)
    {
        _print_error_internal(file, line, "Realloc failed.");
        exit(-1);
    }
    return new_ptr;
}


/**
* @param lowerLimit     lower limit.
* @param upperLimit     upper limit.
*
* @return A random integer within the given range (including the limits of that range).
*/
int getRandIntInRange(int lowerLimit, int upperLimit)
{
    int randNum = lowerLimit + rand() % (upperLimit - lowerLimit + 1);
    
    return randNum;
}


/*
* Converts a string of format e.g. "16MB" to its byte counterpart.
* @returns The counterpart in bytes, otherwise 0 on errors.
*/
long int convertFormatToBytes(const char *input)
{
    long int bytes = 0, order = 0;
    int numStart = 0, numStop = 0;
    int i = 0;
    char *numS = NULL;



    // Find where the numeric part ends
    while (input[i] >= '0' && input[i] <= '9') 
    {
        i++;
    }
    numStop = i-1;


    // Ensure there's a number
    if (numStop == 0 && !(input[numStop] >= '0' && input[numStop] <= '9'))
    {
        fprintf(stderr, "Invalid input: no number found in '%s'\n", input);
        return 0;
    }
    

    // Extract and convert the number
    numS = (char *) MyCalloc(numStop + 2, sizeof(char));      // +2, 1 for the last digit and 1 char for the terminating character
    strncpy(numS, input, numStop + 1);    // copy the numeric part
    numS[numStop+1] = '\0';     // Terminate the string
    bytes = atoi(numS);
    free(numS);


    // Handle format
    // After the numeric part there should be 1-2 characters indicating the size e.g. "GB", "MB", "KB", "B"
    if((input[i] == 'G' || input[i] == 'g') && (input[i+1] == 'B' || input[i+1] == 'b'))
    {
        order = 1024*1024*1024; // or 2 << 30
    }
    else if((input[i] == 'M' || input[i] == 'm') && (input[i+1] == 'B' || input[i+1] == 'b'))
    {
        order = 1024*1024;
    }
    else if((input[i] == 'K' || input[i] == 'k') && (input[i+1] == 'B' || input[i+1] == 'b'))
    {
        order = 1024;
    }
    else if(input[i] == 'B' || input[i] == 'b')
    {
        order = 1;
    }
    else
    {
        print_error("Unknown format '%s', expected something like '<int><format>' (e.g. 16MB) where int is an integer and format is some form of byte order e.g. 'MB'.\n", input);
        order = 0;
    }
    
    
    bytes *= order;     // Multiply with order to get the total bytes
    if(bytes < 0)
    {
        print_error("Possible overflow, bytes shouldn't be a negative number...\n");
        return 0;
    }

    //printf("DEBUG: returning %d bytes\n", bytes);
    return bytes;
}


/*
* Fills the given buffer with the given string pattern. Undefined behaviour if given wrong buffer sizes.
* Note, cudaMemCpy will throw invalid argument error if this buffer overflows...
*
* @param buff           Buffer that will be filled with the given pattern.
* @param buff_size      Is assumed that it includes space for '\0'.
* @param pattern        Buffer that determines the pattern to fill the given buffer.
* @param pattern_size   Is assumed that it doesn't count the '\0'.
*/
void fillWithPattern(char *buff, ssize_t buff_size, const char *pattern, ssize_t pattern_size)
{
    ssize_t i;


    // Integrity check
    if(buff_size <= 0 || pattern_size <= 0 || pattern_size > buff_size)
    {
        print_error("Sizes are not correct, buff_size: %ld, pattern_size: %ld\n", buff_size, pattern_size);
        return;
    }

       
    for(i = 0; i < (buff_size - pattern_size); i += pattern_size)
    {
        memcpy(&buff[i], pattern, pattern_size);
    }
    
    memcpy(&buff[i], pattern, buff_size - i - 1);
    buff[buff_size - 1] = '\0';
    
    //print_debug("Filled buffer is: %s\n", buff);
}


/*
* Calculates the throughput in MB given the size and the time taken to process that size.
* @param time Time in seconds.
* @param size Size in bytes.
*/
double calculate_throughput_MB_s(long int size, double time)
{
    double throughput_MBps;
    
    throughput_MBps = ((double) size / (1024.0 * 1024.0)) / (time);

    return throughput_MBps;
}


/*
* Calculates the throughput in GB given the size and the time taken to process that size.
* @param size Size in bytes.
* @param time Time in seconds.
*/
double calculate_throughput_GB_s(long int size, double time)
{
    double throughput_GBps;
    
    throughput_GBps = ((double) size / (1024.0 * 1024.0 * 1024.0)) / (time);

    return throughput_GBps;
}


/*
* Splits the given buffer based on the given delimeter. User should call my free function or 
* free the memory (each cell + the array) when he's done with it.
* @param buff A string buffer.
* @param buff_len The length of the string (not the buffer).
* @param delim The character that will be used as a delimeter.
* @return An array of strings that contains an extra slot with NULL to mark the end of the array.
*/
char **split_string(const char *buff, int buff_len, const char delim)
{
    int i, j, k, array_len, str_start;
    char **split_array = NULL, *tmp_str = NULL, **tmp_arr;


    if(buff == NULL)
    {
        fprintf(stderr, "Error in %s, line %d: buff is NULL\n", __FILE__, __LINE__);
        exit(-1);
    }


    array_len = 1;
    split_array = (char **) malloc(array_len * sizeof(char *));
    if(split_array == NULL)
    {
        fprintf(stderr, "Error in %s, line %d when allocating memory.\n", __FILE__, __LINE__);
        exit(-1);
    }


    str_start = 0;
    for(i = 0; i < buff_len; i++)   // "This is a test"
    {
        if(buff[i] == delim)
        {
            tmp_str = (char *) malloc((i - str_start + 1)*sizeof(char));    // +1 for the "\0"
            if(tmp_str == NULL)
            {
                fprintf(stderr, "Error in %s, line %d when allocating memory.\n", __FILE__, __LINE__);
                exit(-1);
            }

            // Manually copy the characters (cuz why not)
            for(k = 0, j = str_start; j < i; j++, k++)
            {
                tmp_str[k] = buff[j];
            }
            tmp_str[k] = '\0';

            //print_debug("%s", tmp_str);

            // Add the string to my array
            split_array[array_len - 1] = tmp_str;
            array_len++;
            tmp_arr = realloc(split_array, array_len * sizeof(char *));
            if(tmp_arr == NULL)
            {
                fprintf(stderr, "Error in %s, line %d when allocating memory.\n", __FILE__, __LINE__);
                exit(-1);
            }
            split_array = tmp_arr;
            split_array[array_len - 1] = NULL;

            str_start = i+1;    // The start of the next substring
        }
    }

    // If the buffer doesn't end with a delimeter, get the final substring
    if(str_start != i)
    {
        tmp_str = (char *) malloc((i - str_start + 1)*sizeof(char));    // +1 for the "\0"
        if(tmp_str == NULL)
        {
            fprintf(stderr, "Error in %s, line %d when allocating memory.\n", __FILE__, __LINE__);
            exit(-1);
        }

        // Manually copy the characters (cuz why not)
        for(k = 0, j = str_start; j < i; j++, k++)
        {
            tmp_str[k] = buff[j];
        }
        // If the string ends with \n remove it.
        if(tmp_str[k-1] == '\n')
            tmp_str[k-1] = '\0';
        else
            tmp_str[k] = '\0';

        //print_debug("%s", tmp_str);

        // Add the string to my array
        split_array[array_len - 1] = tmp_str;
        array_len++;
        split_array = realloc(split_array, array_len * sizeof(char *));
        if(split_array == NULL)
        {
            fprintf(stderr, "Error in %s, line %d when allocating memory.\n", __FILE__, __LINE__);
            exit(-1);
        }
        split_array[array_len - 1] = NULL;
    }
    //print_debug("Size :%d\n", array_len);

    return split_array;
}


/*
* Converts the given integer to a null-terminated string. (Reverse of atoi!)
* @param x The integer you want to convert!
* @return A newly allocated string! Free the memory when you are done with it.
*/
char *int_to_string(int x)
{
    int x_str_size;
    char *toStr = NULL;

    x_str_size = snprintf(NULL, 0, "%d", x);
    toStr = (char *) malloc((x_str_size + 1) * sizeof(char));

    if(toStr == NULL)
    {
        fprintf(stderr, "Error in %s, line %d when allocating memory.\n", __FILE__, __LINE__);
        exit(-1);
    }


    snprintf(toStr, x_str_size + 1, "%d", x);
    return toStr;
}


/*
* Appends the given integer to the given buffer, User must check that the buffer is large enough for this action otherwise behaviour
* is undefined.
*
* @returns Nothing, the result is appended in the given buffer.
*/
void strcat_int(char *buffer, int x)
{
    char *tmp_str = int_to_string(x);
    strcat(buffer, tmp_str);
    free(tmp_str);
    tmp_str = NULL;
}


/*
* @param str_array A string array that has an extra spot with NULL to mark the end.
* @return The size of a string array without including the NULL cell at the end.
*/
int get_string_array_size(char **str_array)
{
    int i;
    
    if(str_array == NULL)
        return 0;

    i = 0;
    while(str_array[i] != NULL)
    {
        i++;    // step
    }
    return i;
}

/*
* Prints all the strings in the given string array.
* @param str_array A string array that contains an extra slot with NULL to mark the end of the array.
*/
void print_string_array(char **str_array)
{
    int i;
    
    if(str_array == NULL)
        return;

    i = 0;
    while(str_array[i] != NULL)
    {
        print_info("%s", str_array[i]);
        i++;    // step
    }
}


/*
* Frees the given array of strings.
* @param An array of strings.
*/
void free_string_array(char **str_array)
{
    int array_index = 0;

    if(str_array == NULL)
        return;

    while (str_array[array_index] != NULL)
    {
        // free all the strings in the array.
        free(str_array[array_index]);
        str_array[array_index] = NULL;
        array_index++;
    }

    // Free the array (the space that used to hold pointers).
    free(str_array);
}


/*
 *  Prints the given array as a histogram
 * 
*/
void print_histogram(int *array, int length)
{
    int i;

    printf("Histogram:\n");
    for (i = 0; i < length; i++)
    {
        printf("[%4d]:\t\t\t%d\n", i, array[i]);
    }
}


/*
* Checks the first line of the given .csv (header line) and checks if it matches with the given fields.
* If the headers does not match it creates a new file with the given headers, copies the rest of the file and tries to replace
* the old file with the new.
* Also good for initializing headers for .csv files
*
* Notes:
*   - arguments must end with NULL, e.g. (fd, "date", "time1", "time2", NULL);
*   - file will be opened with O_RDWR and 'close' in the function.
*/
void checkAndReplaceCSVHeaders(const char *filename, ...)
{
    int fd;

    char expected_header[BUFF_SIZE] = {0};
    const char *field;
    char actual_header[BUFF_SIZE] = {0};
    size_t total_read = 0;
    ssize_t bytes_read;

    const char *arg;
    va_list args;
    
    
    // Open given file
    fd = open(filename, O_RDWR | O_APPEND | O_CREAT, 0666);
    if(fd < 0)
    {
        print_error("Error opening csv file '%s'.", filename);
        return;
    }



    // Read char by char until newline or EOF
    while ((bytes_read = read(fd, &actual_header[total_read], 1)) > 0)
    {
        // Check for newline
        if (actual_header[total_read] == '\n')
        {
            actual_header[++total_read] = '\0';
            break;
        }

        // Check for max length
        if (++total_read >= BUFF_SIZE - 1)
        {
            print_error("Header too long");
            close(fd);
            return;
        }
    }

    // Build expected header string
    va_start(args, filename);
    if ((field = va_arg(args, const char *)) != NULL)
        strcat(expected_header, field);

    while ((field = va_arg(args, const char *)) != NULL) 
    {
        strcat(expected_header, ",");
        strcat(expected_header, field);
    }
    strcat(expected_header, "\n");
    va_end(args);
    //print_debug("expected_header:%sactual_header:%s\n", expected_header, actual_header);


    print_before_done("Checking .csv header");
    // Compare actual vs expected
    if (strcmp(actual_header, expected_header) == 0) 
    {
        close(fd);
        print_done();
        return; // Header matches, nothing to do
    }


    print_fail();
    print_before_done("Found different headers, creating a new .csv copy");

    // Header mismatch: rewrite file
    int tmp_fd = open(TMP_CSV_NAME, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (tmp_fd < 0) 
    {
        print_fail();
        print_error("Failed to open temporary .csv file.");
        close(fd);
        return;
    }

    // Write new header
    if (write(tmp_fd, expected_header, strlen(expected_header)) < 0)
    {
        print_fail();
        print_error("Failed to write new header.");
        close(tmp_fd);
        close(fd);
        return;
    }


    // Copy remaining content
    char buffer[4*BUFF_SIZE];       // 4KB
    ssize_t n;
    while ((n = read(fd, buffer, sizeof(buffer))) > 0)
    {
        if (write(tmp_fd, buffer, n) < 0)
        {
            print_fail();
            print_error("Failed to write data to temp file.");
            close(tmp_fd);
            close(fd);
            return;
        }
    }
    close(tmp_fd);
    close(fd);
    print_done();


    // Rename temp file to original file
    print_before_done("Trying to replace old .csv file");
    if (rename(TMP_CSV_NAME, filename) != 0)
    {
        print_fail();
        print_error("Failed to replace the original file.");
        return;
    }
    print_done();
}


/*
* Appends to the end of the given file, must be opened with "O_APPEND".
* The number of arguments is determined by the size of the string "format".
* The current date is inserted before everything else.
*
* Supported data types:
* s -> char * (String)
* d -> int (Decimal)
* l	-> long (Long integer) (_off_t is also long)
* z -> size_t (unsigned long long)
* f	-> float/double (Promoted to double in ...)
* u	-> unsigned int
* x	-> Hex
*
* Example call: append_csv(fd, "sdf", "OK", 123, 3.1415);  // => [time],OK,123,3.141500
*/
void append_csv(const char *filename, const char *format, ...)
{
    int fd;

    time_t t;
    struct tm *tm_info;
    char time_buffer[30];

    va_list args;


    fd = open(filename, O_RDWR | O_APPEND | O_CREAT, 0666);
    if(fd < 0)
    {
        print_error("Error opening csv file to append.");
        return;
    }


    // Get the current time
    time(&t);
    tm_info = localtime(&t);

    // Format the time as "[day-month-year hour:minutes:seconds]"
    strftime(time_buffer, sizeof(time_buffer), "[%d-%b-%y %H:%M:%S]", tm_info);

    // Print the date to the log file (helps to identify different executions)
    dprintf(fd, "%s", time_buffer);


    // Start processing arguments
    va_start(args, format);

    for (const char *f = format; *f != '\0'; f++) 
    {
        if (*f == 's')  // string
        {  
            char *str = va_arg(args, char *);
            dprintf(fd, ",%s", str);
        }
        else if (*f == 'd')  // int
        {  
            int val = va_arg(args, int);
            dprintf(fd, ",%d", val);
        }
        else if (*f == 'l')  // long
        {  
            long val = va_arg(args, long);
            dprintf(fd, ",%ld", val);
        }
        else if (*f == 'z')  // size_t
        {
            size_t val = va_arg(args, size_t);
            dprintf(fd, ",%lu", val);
        }
        else if (*f == 'f')  // float promoted to double
        {  
            double val = va_arg(args, double);
            dprintf(fd, ",%.9f", val);      // adjust precision if needed
        }
        else if (*f == 'u')  // unsigned int 
        {  
            unsigned int val = va_arg(args, unsigned int);
            dprintf(fd, ",%u", val);
        }
        else if (*f == 'x')  // hexadecimal
        {  
            int val = va_arg(args, int);
            dprintf(fd, ",0x%x", val);
        }
        else
            dprintf(fd, ",<UNKNOWN>");
    }

    va_end(args);
    dprintf(fd, "\n");  // End the CSV line
    close(fd);
}


/**
* Writes a CSV file given multiple columns of data.
* E.g. "write_csv_bulk(timeFileNameReadCold, iterations_read, 2, "%.12f", elapsed_timeRead, "%ld", chunks_read);"
*
* @param filename      Name of the CSV file to write to.
* @param count         Number of entries in each array.
* @param columns       Number of columns (arrays).
* @param ...           For each column: format string (e.g., "%.12f" or "%ld"), pointer to array (double*, int*, etc.)
*/
int write_csv_bulk(const char* filename, size_t count, int columns, ...)
{
    va_list args;
    int fd;


    fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if(fd < 0) 
    {
        perror("Error opening file");
        return EXIT_FAILURE;
    }


    va_start(args, columns);

    // Arrays of format strings and data pointers
    const char** formats = (const char**) malloc(columns * sizeof(char*));
    void** data_ptrs = (void**) malloc(columns * sizeof(void*));

    if(!formats || !data_ptrs) 
    {
        print_error("Memory allocation failed.");
        close(fd);
        return EXIT_FAILURE;
    }

    // Get all the args
    for(int i = 0; i < columns; i++) 
    {
        formats[i] = va_arg(args, const char*);
        data_ptrs[i] = va_arg(args, void*);
    }
    va_end(args);


    for(size_t i = 0; i < count; i++)
    {
        for(int j = 0; j < columns; j++)
        {
            char buffer[64];

            if (strchr(formats[j], 'f')) 
            {
                double* array = (double*)data_ptrs[j];
                snprintf(buffer, sizeof(buffer), formats[j], array[i]);
            }
            else if (strchr(formats[j], 'l')) 
            {
                long* array = (long*)data_ptrs[j];
                snprintf(buffer, sizeof(buffer), formats[j], array[i]);
            }
            else if (strchr(formats[j], 'd')) 
            {
                int* array = (int*)data_ptrs[j];
                snprintf(buffer, sizeof(buffer), formats[j], array[i]);
            }
            else
            {
                fprintf(stderr, "Unsupported format: %s\n", formats[j]);
                continue;
            }

            dprintf(fd, "%s%s", buffer, (j == columns - 1) ? "\n" : ",");
        }
    }

    close(fd);
    free(formats);
    free(data_ptrs);

    return EXIT_SUCCESS;
}