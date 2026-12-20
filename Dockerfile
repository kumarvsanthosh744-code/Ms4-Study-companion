FROM gcc:latest
RUN apt-get update && apt-get install -y ttyd && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY . .
RUN gcc ms4.c -o app
EXPOSE 10000
CMD ["sh", "-c", "ttyd -W -p ${PORT:-10000} ./app"]
