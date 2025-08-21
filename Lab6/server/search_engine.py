import nltk

nltk.download("punkt")
nltk.download('stopwords')

import pickle
import os
import regex as re
from nltk.corpus import stopwords
from string import punctuation
from nltk.stem import PorterStemmer
from scipy import sparse
from scipy.sparse.linalg import svds, norm
from config import *
import numpy as np
import urllib.parse

class SearchEngine:
    def __init__(self):
        print("__________________________________________________")
        print("Initializing search engine:")
        print("__________________________________________________")

        print("Loading dictionary..")
        with open(PATH_TO_DICTS_AND_MATRICES + "dictionary.pkl", 'rb') as file:
            self.dict_of_words = pickle.load(file)

        print("Loading bag-of-words matrix from file..")
        with open(PATH_TO_DICTS_AND_MATRICES + "A.pkl", 'rb') as file:
            self.A = pickle.load(file)
        
        self.U = {}
        self.DV = {}
        self.D = {}
        self.V = {}
        self.svd_norm = {}
        self.__init_approx(100)
        self.__init_approx(1000)
        self.__init_approx(5000)
        self.__init_approx(10000)

        print("Initializing stemmer and stop words dictionary..")
        self.PS = PorterStemmer()
        self.stop_words = list(map(lambda x: self.PS.stem(x.lower()), stopwords.words('english')))
        self.punctuation = list(punctuation)

        print("Loading article names..")
        self.all_processed_files = os.listdir("./processed_articles")

        print("__________________________________________________")
        print("Initialization finished!")


    def search(self, query, results_count, use_low_rank_approx, k = None):
        tokens = re.split(r"[^A-Za-z0-9]", query)
        tokens = list(map(lambda x: self.PS.stem(x.lower()), tokens))
        cleaned_tokens = [token for token in tokens if token not in self.stop_words and token not in self.punctuation and token != ""]

        inds = []
        vals = []

        for i, w in enumerate(self.dict_of_words):
            c = 0
            for t in cleaned_tokens:
                if w == t: 
                    c += 1
                if c > 0:
                    inds.append(i)
                    vals.append(c)

        q = sparse.csr_matrix((vals, ([0]*len(inds), inds)), shape = (1, 50000), dtype = np.float32)
        q_len = sparse.linalg.norm(q)

        if q_len < 1e-10: return [{"fit": 0, "title": "No matching results!", "url": ""}]

        q = q / q_len

        if not use_low_rank_approx:
            qA = q @ self.A
            qA = qA.toarray()
        else:
            qA = (q @ self.U[k]) @ self.DV[k]
            qA = qA.flatten() / self.svd_norm[k]
        
        qA = list(enumerate(qA.flatten().tolist()))
        qA.sort(key = lambda x: abs(x[1]), reverse = True)

        results = []

        for i in range(results_count):
            name = self.all_processed_files[qA[i][0]]
            name = name[:name.rindex(".")]
            title = urllib.parse.unquote(name)
            title = title.replace('_', ' ')
            results.append({"fit": round(qA[i][1] * 100, 2), "title": title, "url": "https://en.wikipedia.org/wiki/" + name})
        return results

    def __init_approx(self, k):
        if os.path.isfile(PATH_TO_DICTS_AND_MATRICES + f"U{k}.pkl"):
            print(f"Loading low rank approximation (k = {k}) from files..")
            with open(PATH_TO_DICTS_AND_MATRICES + f"U{k}.pkl", 'rb') as file:
                self.U[k] = pickle.load(file)
            with open(PATH_TO_DICTS_AND_MATRICES + f"DV{k}.pkl", 'rb') as file:
                self.DV[k] = pickle.load(file)
            with open(PATH_TO_DICTS_AND_MATRICES + f"D{k}.pkl", "rb") as file:
                self.D[k] = pickle.load(file)
            with open(PATH_TO_DICTS_AND_MATRICES + f"V{k}.pkl", "rb") as file:
                self.V[k] = pickle.load(file)
        else:
            print(f"Creating low rank approximation and saving to files (k = {k})..")
            self.U[k], d, V = svds(self.A, k = k)
            self.DV[k] = sparse.diags(d) @ V
            with open(PATH_TO_DICTS_AND_MATRICES + f"U{k}.pkl", "wb") as out:
                pickle.dump(self.U[k], out)
            with open(PATH_TO_DICTS_AND_MATRICES + f"DV{k}.pkl", "wb") as out:
                pickle.dump(self.DV[k], out)
            with open(PATH_TO_DICTS_AND_MATRICES + f"D{k}.pkl", "wb") as out:
                pickle.dump(sparse.diags(d), out)
            with open(PATH_TO_DICTS_AND_MATRICES + f"V{k}.pkl", "wb") as out:
                pickle.dump(V, out)
        
        if os.path.isfile(PATH_TO_DICTS_AND_MATRICES + f"norm{k}.pkl"):
            print(f"Loading norm for k = {k}..")
            with open(PATH_TO_DICTS_AND_MATRICES + f"norm{k}.pkl", "rb") as file:
                self.svd_norm[k] = pickle.load(file)
        else:
            print(f"Calculating norm for k = {k}..")
            self.svd_norm[k] = np.sqrt(np.sum((self.U[k]**2 @ self.DV[k]**2), axis = 0))
            with open(PATH_TO_DICTS_AND_MATRICES + f"norm{k}.pkl", "wb") as out:
                pickle.dump(self.svd_norm[k], out)


        
