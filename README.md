# WEB Server

This is a small notion tab to keep tabs on the tasks that should be implemented or know about in regards to this specific project / the whole concept of HTTP.

# What is a web server?

A web server is a piece of software that sits on a computer and processes “requests” sent from another computer to display content on a webpage, two of the most known web servers are APACHE and NGINX.

These requests are sent while following a set of guidelines; often called Protocols; that help to “unanimize” the process of sending data from a client to a server and vice versa.

One of these protocols is called the HyperText Transfer Protocol; short for HTTP, It serves as an application layer in the “internet protocol suite” that both parties follow for a correct data transmission sequence.

# Internet Protocol Suite

The internet protocol is a series of rules that ensures that a set of data is sent correctly through all the needed networks and reaches its desired destination. 

Each data is reduced to a series of sequences called packets; these packets are sent with a header that contains information about the destination i.e an IP address that the router can use to ensure that said packets are sent to the correct address. 

There are four general layers that the IPS follows, going from the top layer down we have; the application later, which holds itself different protocols, such as the HTTP and Domain resolvers (A system that translates the IP addresses to a human readable text e.g: [google.com](http://google.com) = [142.250.72.142](http://google.com).

The second layer; called the transport layer, defines how the transmission of said data packets is meant to be sent, some of the used protocols are TCP (Transport Layer Protocol) and UDP (User Datagram Protocol), TCP is widely used instead of UDP since the latter doesn’t require any check for data packets integrity, unlike TCP. this is further explained in the Network Layer because it doesn’t bear the potency to check if the packets are being sent correctly or not, thus TCP provides a reliable communication. 

The Network layer is where the packets are handled and proceed to transmit from and to the internet by appending the IP address of the recipient to said packets while also using the shortest route and either IPv4 or IPv6 protocols.

The link layer is the last layer of the OSI model and as the name suggests; frames or links all the received data packets, it also handles the current state of the connection and is responsible for its maintenance and error control for the received data packets.

*It should be known that the former explanation is base level with a lot of details glossed over and not mentioned for simplicity’s sake, for more information please take a look at the resources mentioned below.*

![Untitled](MD-Content/Untitled.png)

# HTTP server, What do? 😐

Now, this project is pretty much “create your own version of NGINX but worse in every conceivable way” and so, to make this web server we need to understand first how web servers like NGINX or APACHE work.

Some of you who already worked on 42Inception, have had some limited experience with NGINX and how to play around with its configuration, Although that will come in handy later on, I want you to flush your mind from all of that acquired knowledge and walk with me for a second.

HTTP is considered the backbone of the Internet, it can be described in 6 general points:

## Client / Server model :

HTTP follows the standard “Client/server” model or rather “Request/response” as it is often referred to, where the web browser is considered the client that sends the request, and the wanted website is the server that is responsible for returning the page i.e response

## Stateless protocol :

Every transaction made through HTTP is independent from the last one and not related to any previous or later transaction, meaning that after a page refresh; the HTTP doesn’t hold any data nor any information about the last state of the page.

*There is an exception to this point, with the introduction of other concepts such as Cookies, but that’s for another day.*

## App layer protocol :

As mentioned above, HTTP sits at the very top of the application layer of the OSI model, acting as the first/last step for network communication, and sending/receiving data.

## Client actions :

Each request made by a client is specified via an action; often referred to as “methods”; Some of these methods are (GET, POST, and DELETE), which will be the methods we will have to recreate in this project since they’re handled by the server.

## Server status codes :

HTTP defines response status codes which are essentially an identifier of the current state of the connection, each group of numbers aims to give additional information about said state, below is a summary of what each group means. 

| 1xx | Items in progress.
 |
| --- | --- |
| 2xx | Successful response |
| 3xx | Redirects, which tell the browser to look someplace else |
| 4xx | Browser errors, also called client errors |
| 5xx | Server errors |

These numbers aren’t words written in stones, you can configure any status code you want for any information you want to show, but these are the standards that everyone uses, and so; for better cohesion, it is better to use the same codes for the same errors/information.

## Headers support

Alongside the methods getting sent, additional information is required to specify the details about the data that is requested, this data with the method is packeted in what we call a header that can be read and parsed or even modified.

*This is a rundown of the things you need to know before starting to work on the project, for more information, read the sources I provide at the end of the markdown.*

*This goes without saying; if you face any error in the prior later segments; please don’t hesitate to contact me; as I will make sure to correct myself when mistaken about a concept or application.*

# Making the Web Server.

## Requests :

*From what we’ve said earlier; server/client communication is elemental for an HTTP server; and we are going to replicate the same behavior, but first, we need to understand what a request (demand for data on behalf of the client) is and how to recreate said behavior.*

### What is a request?

A request is a message sent from a client to a server and it includes directives that the server needs in order to serve back a valid response.

The first line of the request message includes ******three****** elements separated by a space which are :

              Method *SP* URI *SP* HTTP-version *CRLF*

### Method :

The Method is the indicator of the action to be executed by the server on the resource specified in the URI, it is case-sensitive.

Some of the known methods are :

**→GET :** 

The GET method means “to retrieve” information specified in the URI. This method can either be ***conditional*** if the request message includes “If-modified-since ***or*** If-match *****or***** If-range” or ********************partial******************** if the request header includes a Range header field, this ensures the minimal uses of network activity when delivering packets that the user has already obtained a partial version of.

**→POST :**

The POST method means “to insert” information specified in the URI and turn it into a subordinate of the already existent content/directory by covering the following functions :

→ Annotation of already existing resources.

→Posting new content into the server (bulletin board - newsgroup - mailing list …)

→Appending data chunks into already established databases.

**→DELETE :**

The DELETE method means “to remove” the resource specified in the URI. although this method can be overridden by the server in some cases, it should be required; at the time of serving a “DELETE” method, for the server to have the intention of deleting wanted content.

### URI :

The URI (or Request-URI to be more specific), is an acronym for “Uniform Resource Identifier”, it serves to identify the resource upon which to apply the request.

*For more information about URI, here is the link to the [RFC](https://datatracker.ietf.org/doc/html/rfc2068#section-5.1.2)* 

### GET Method :

In order to replicate the GET method, you need to understand what GET does under the hood or rather, how GET gets ‘🙂’ the location that the client or browser wants to be as a response.