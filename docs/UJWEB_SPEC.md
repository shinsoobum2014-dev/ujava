# UJWEB Full-Stack Web Platform Plan

UJWEB is the planned first-party web framework for UJAVA. The target is full-stack development: browser-facing pages, backend request handlers, APIs, and database access.

## Planned modules

- `ujava.web`: application and routing APIs
- `ujava.http`: HTTP request/response and server
- `ujava.html`: safe HTML construction and templates
- `ujava.css`: static stylesheet asset support
- `ujava.js`: JavaScript asset integration (not a JavaScript runtime)
- `ujava.api`: REST endpoints and JSON responses
- `ujava.auth`: sessions, authentication, and authorization
- `ujava.websocket`: real-time bidirectional communication
- `ujava.deploy`: build and deployment packaging
- `ujava.database`: UJDB embedded and server connectors

## Intended project layout

```text
MyWebsite/
  src/Main.uj
  public/index.html
  public/style.css
  public/script.js
  database/
  config/
  ujava.project
```

## Intended command-line workflow

```sh
ujava web create MyWebsite
ujava web run
ujava web build
ujava web test
ujava web deploy
```

## Intended programming model

The API design will provide route registration, request and response objects, HTML templates, static file hosting, JSON serialization, REST handlers, middleware, sessions, and database access.

Example of target syntax (design illustration only; not executable in the current compiler):

```uj
import ujava.web.*;

class Main {
    static void main() {
        WebServer app = new WebServer(8080);
        app.get("/", request -> {
            return HTML.page("My Website", "<h1>Hello UJAVA!</h1>");
        });
        app.start();
    }
}
```

## Security requirements

Before a production release, UJWEB must include safe output encoding, request-size limits, secure cookie options, password hashing through a reviewed cryptographic implementation, TLS support through a maintained system library, authorization checks, and protections against path traversal and injection.

## Implementation status

UJWEB is a design specification only. HTTP server, routing, templates, API framework, deployment commands, and browser integration have not yet been implemented. UJAVA's parser also does not yet support imports, lambdas, or the example syntax above.
