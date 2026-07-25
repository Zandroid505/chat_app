FROM docker.io/redhat/ubi10:latest

# C++ packages.
RUN dnf install -y g++ \
		   gdb \
		   cmake \
		   ninja-build


