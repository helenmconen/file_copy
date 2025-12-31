# הגדרת המהדר
CC = gcc
# דגלים לקומפילציה: -Wall מציג את כל האזהרות
CFLAGS = -Wall

# שם קובץ ההרצה
TARGET = my_copy

# ברירת המחדל - מה קורה כשמריצים make
all: $(TARGET)

$(TARGET): my_copy.c
	$(CC) $(CFLAGS) -o $(TARGET) my_copy.c

# ניקוי קבצי עזר
clean:
	rm -f $(TARGET)