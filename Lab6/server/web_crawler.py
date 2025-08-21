import requests
from bs4 import BeautifulSoup
from collections import deque
import re
from config import *

downloaded_urls = set()

urls_queue = deque()
urls_queue.append(ORIGIN_FOR_CRAWLING)

to_process = set()
to_process.add(ORIGIN_FOR_CRAWLING)

while len(downloaded_urls) < ARTICLES_TO_DOWNLOAD and len(urls_queue) > 0:
    curr_url = urls_queue.popleft()
    if curr_url in downloaded_urls: continue
    print("REQ", curr_url)
    downloaded_urls.add(curr_url)
    to_process.remove(curr_url)
    
    title = curr_url[curr_url.rfind("/")+1:]
    response = requests.get(curr_url)
    soup = BeautifulSoup(response.content, "html.parser")

    body = soup.select("#bodyContent")
    file = open("articles/"+title+".txt", "w", encoding="utf-8")
    
    file.write(body[0].text)

    if len(downloaded_urls) + len(to_process) >= ARTICLES_TO_DOWNLOAD: continue

    links = soup.select("a[href]")
    for link in links:
        url = link["href"]
        full_url = "https://en.wikipedia.org" + url
        if (full_url not in to_process) and (full_url not in downloaded_urls) and re.search(r"^\/wiki\/[^\/:#*]*$", url) and url != "/wiki/Main_Page" and url.find("disambiguation") == -1:
            urls_queue.append(full_url)
            to_process.add(full_url)