FROM ubuntu:22.04
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y iproute2 iputils-ping net-tools tshark && rm -rf /var/lib/apt/lists/*
CMD ["sleep","infinity"]
