# Network adapters

Transport backends implement stable interfaces; they do not own application policy or protocol state machines. Linux epoll, Windows IOCP, and BSD kqueue are the planned native backends. libuv remains an optional/legacy integration boundary until separately reviewed.
