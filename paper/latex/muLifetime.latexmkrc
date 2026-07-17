# .latexmkrc
$pdflatex = 'pdflatex -interaction=nonstopmode -synctex=1 -file-line-error %O %S';
$bibtex = 'biber %O %B';
$bibtex_use = 2;   # 2 = biber