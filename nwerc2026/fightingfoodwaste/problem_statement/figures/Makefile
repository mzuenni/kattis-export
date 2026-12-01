.PHONY: all

default: all

all: illustration_sample1.pdf

illustration_sample1.pdf: illustration_sample1.tex food-icons.tex
	pdflatex -halt-on-error -interaction=nonstopmode illustration_sample1.tex
