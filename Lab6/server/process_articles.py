import nltk

nltk.download("punkt")
nltk.download('stopwords')

from nltk.tokenize import word_tokenize
from nltk.corpus import stopwords
from string import punctuation
from nltk.stem import PorterStemmer
import regex as re
import pickle
import os
from collections import Counter
from config import *

ps = PorterStemmer()
stop_words = list(map(lambda x: ps.stem(x.lower()), stopwords.words('english')))
punctuation = list(punctuation)

all_words = {}
word_in_files = {}

processed = 0

for f in os.listdir(PATH_TO_ARTICLES):
    with open(PATH_TO_ARTICLES + f, "r", encoding="utf-8") as file:
        content = file.read()
        tokens = re.split(r"[^A-Za-z0-9\]]", content)
        tokens = list(map(lambda x: ps.stem(x.lower()), tokens))
        cleaned_tokens = [token for token in tokens if token not in stop_words and token not in punctuation and token != "" and token[-1] != "]"] 

        word_dict = {}

        added_f = False

        for w in cleaned_tokens:
            if w in word_dict:
                word_dict[w] += 1
            else:
                word_dict[w] = 1
            if w in word_in_files:
                if not added_f:
                    word_in_files[w] += 1
                    added_f = True
            else:
                word_in_files[w] = 1

        all_words = dict(Counter(all_words) + Counter(word_dict))       

        with open(PATH_TO_PROCESSED_ARTICLES + f[:f.find(".txt")] + ".pkl", "wb") as out:
            pickle.dump(word_dict, out)


        processed += 1

        print(f"Processed: {processed} files")


dictionary = dict(sorted(all_words.items(), key=lambda item: item[1], reverse=True)[:DICTIONARY_SIZE])

with open(PATH_TO_DICTS_AND_MATRICES + "dictionary.pkl", "wb") as out:
    pickle.dump(dictionary, out)

word_in_files_adj = dict(item for item in word_in_files.items() if item[0] in dictionary)

with open(PATH_TO_DICTS_AND_MATRICES + "words_usage.pkl", "wb") as out:
    pickle.dump(word_in_files_adj, out)
