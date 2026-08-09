FROM docker.io/redhat/ubi10:latest

# C++ packages, git.
RUN dnf install -y g++ \
		   gdb \
		   cmake \
		   ninja-build \
		   git


