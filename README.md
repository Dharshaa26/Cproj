# Ticket Management System

## Backend in C using CGI
## Frontend in HTML/CSS

### Setup Instructions:

1. Compile the C file:
```
gcc ticket_manager.c -o ticket_manager.cgi
```

2. Move `ticket_manager.cgi` to your web server's CGI-bin directory (e.g., `/usr/lib/cgi-bin/` on Apache).

3. Place `index.html` and `style.css` in your web server's public HTML directory (e.g., `/var/www/html/`).

4. Ensure `tickets.txt` has write permissions:
```
chmod 666 tickets.txt
```

5. Access the system via browser at:
```
http://localhost/index.html
```
