# http-proxy
Build the Project

Clean and compile the project using make:

make clean
make

If the build is successful, an executable named proxy will be created in the current directory.

Run the Proxy Server

Start the proxy server by specifying a port number (for example, 8080):

./proxy 8080

Expected output:

Proxy listening on port 8080

Leave this terminal running and open a new terminal for testing.

Test HTTP Requests (GET)
curl -v -x http://127.0.0.1:8080 http://example.com

Expected result:

HTTP/1.1 200 OK

HTML content of example.com is returned

Test HTTPS Requests (CONNECT)
curl -v -x http://127.0.0.1:8080 https://example.com

Expected result:

CONNECT example.com:443

HTTP/1.1 200 Connection Established

TLS handshake output

Page content returned successfully

This confirms that HTTPS tunneling using the CONNECT method is working.

Test HTTP POST Requests
curl -v -x http://127.0.0.1:8080 \
     -d "a=1&b=2" \
     http://httpbin.org/post

Expected result:

HTTP/1.1 200 OK

JSON response containing:

"form": {
  "a": "1",
  "b": "2"
}

This confirms that POST request body forwarding works correctly.
