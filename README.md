# Cross-http

Cross-platform HTTP server implemented in C using sockets.

## Functionality

The server provides the following core functionalities:

* **Cross-Platform Compatibility:** Designed to work across different operating systems without modifications.
* **HTTP GET Request Handling:** Accepts and processes HTTP GET requests.
* **MIME Type Handling:** Determines and sets the appropriate MIME type for the returned file content.
* **Error Handling:** Provides basic error handling for common issues (e.g., file not found).
* **Connection Closure:** Closes the connection after sending the response.

This server provides a solid foundation for building more complex HTTP servers. 

## Usage

The server can be started using the following command:
```sh
./cross-http
```
Requests can be sent using a web browser to the following URL:
```sh
http://localhost:8080/{filename}
```
where "filename" is the name of a file located in the root directory of the project.
