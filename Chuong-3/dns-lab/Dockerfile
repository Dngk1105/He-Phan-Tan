FROM ubuntu:22.04
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y bind9 bind9utils bind9-doc dnsutils iproute2 iputils-ping procps && rm -rf /var/lib/apt/lists/*
CMD ["sleep","infinity"]
