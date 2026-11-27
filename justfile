#[group(httpd)]
@dev:
  lake build
  lighttpd -D -f ./lighttpd-dev.conf
