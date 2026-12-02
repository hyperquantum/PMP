# Client-server Network Communication Protocol

PMP is a client-server music player and uses a custom binary protocol for
communication between client and server. No JSON or XML is used. This was done
to keep parsing incoming messages as cheap as possible and to keep messages as
small as possible.

The protocol currently runs directly over TCP. Connections are not encrypted.

The communication protocol carries a version number that client and server
communicate to each other. Each change or addition to the communication
protocol should be accompanied by an increment of the version number.

Any changes or additions to the communication protocol on a feature branch
should be considered experimental and not final. If two different feature
branches make their own changes to the communication protocol, those changes
will be incompatible until one branch is merged into the other. A client and a
server built from two different feature branches are likely to have trouble
talking to each other if both branches made changes to the communication
protocol.

Any changes or additions to the communication protocol that are merged to the
main development branch should be considered more or less final, and final
when an official release is created from that source code.

## Compatibility

Backward compatibility is very important.

As stated above in this file, any versions of PMP that were built from code on
a feature branch are not guaranteed to be compatible with anything.

As a general rule, a client or server of today should be able to communicate
with a server or client of seven years ago. When a newer client is talking to
an older server, it may need to disable some features that require a newer
server. But an older client that connects to a newer server should retain all
the functionality it had when communicating with the server version it was
originally designed for.

As an exception to the general rule, it is allowed to break backward
compatibility in serious situations, such as for fixing a security
vulnerability. But any loss of functionality should be kept to a minimum.
