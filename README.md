# PC Software Deployment Tracker

The PC Software Deployment Tracker is a multi-user web application that keeps a central list of the software used across a fleet of computers. It is written in C++ with the Wt web toolkit, runs on the University of North Alabama CSIS server, and is used through a web browser.

There are three user types. Administrators manage user accounts and software categories. Builders manage software items and build sheets. Viewers browse and search software items by category. Every user logs in with a username and password and can only do the actions allowed for their user type.

A user connects to the system and is sent to a home page, then logs in. Based on their user type, they are taken to the Viewer, Builder, or Admin page. These pages read and change data stored in an SQL database.

See additional details in the [Software Requirements Specification](./sdl/documents/srs/srs_tracker.pdf) and [Software  Design Document](./sdl/documents/sdd/sdd_tracker.pdf)

Project created in collaboration with UNA Graduates Drew Estill, Kade Estill, and Snoe Lovvorn
