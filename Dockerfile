FROM gcc:latest
RUN curl -L https://github.com/tsl0922/ttyd/releases/latest/download/ttyd.x86_64 -o /usr/local/bin/ttyd && chmod +x /usr/local/bin/ttyd
WORKDIR /app
COPY . .
RUN gcc ms4.c -o app
EXPOSE 10000
CMD ["sh", "-c", "ttyd -W -p ${PORT:-10000} ./app"]
