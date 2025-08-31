FROM silkeh/clang:latest

# Install required dependencies including missing LLVM dependencies
RUN apt-get update && apt-get install -y \
    cmake \
    build-essential \
    libffi-dev \
    libxml2-dev \
    libedit-dev \
    zlib1g-dev \
    libzstd-dev \
    libcurl4-openssl-dev \
    && rm -rf /var/lib/apt/lists/*

COPY . /app
WORKDIR /app

RUN cmake -B build -S . -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
RUN cmake --build build

CMD ["./build/poc"]